"""
CodeChef submission source importer (local browser-exported JSON).

Imports accepted CodeChef submissions from a browser-exported JSON (or
``.json.gz``) file into ``submissions/codechef/<problem-code>/<submission-id>.<ext>``
and records metadata in ``data/submissions/codechef.json``.
"""

import gzip
import hashlib
import html
import json
import re
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Dict, Iterator, List, Optional, Set, Tuple

from .languages import extension_for_language
from .manifest import (
    ManifestError,
    empty_manifest,
    existing_submission_ids,
    highest_submission_id,
    is_history_complete,
    load_manifest,
    manifest_path,
    merge_submissions,
    save_manifest,
    unresolved_submissions,
    update_sync_state,
    update_unresolved,
)
from .models import SubmissionMetadata
from .paths import build_submission_path, relative_path, sanitize_component
from .reporting import ImportReport

CODECHEF_BASE_URL = "https://www.codechef.com"
CODECHEF_DEFAULT_PAGE_SIZE = 100
CODECHEF_IMPORT_METHOD = "codechef.submissions.export"


class CodeChefError(Exception):
    """Base class for CodeChef importer errors."""


class CodeChefExportError(CodeChefError):
    """Raised when the exported CodeChef JSON is missing or malformed."""


def _int_id(value: Any) -> Optional[int]:
    try:
        return int(str(value))
    except (TypeError, ValueError):
        return None


def _iso_timestamp(value: Any) -> Optional[str]:
    if isinstance(value, (int, float)):
        try:
            return datetime.fromtimestamp(int(value), tz=timezone.utc).isoformat()
        except (OverflowError, OSError, ValueError):
            return None
    if isinstance(value, str) and value.strip():
        text = value.strip()
        if text.isdigit():
            return _iso_timestamp(int(text))
        return text
    return None


def _iso_now(now: Optional[datetime] = None) -> str:
    moment = now or datetime.now(timezone.utc)
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc).isoformat()


_PRE_BLOCK = re.compile(r"<pre\b[^>]*>(.*?)</pre>", re.IGNORECASE | re.DOTALL)


def _unwrap_html_pre(text: str) -> str:
    stripped = text.lstrip()
    if stripped.lower().startswith("<html") or stripped.lower().startswith("<!doctype"):
        match = _PRE_BLOCK.search(text)
        if match:
            return html.unescape(match.group(1)).replace("\r\n", "\n")
    return text


def _extract_code(raw: Dict[str, Any]) -> str:
    for key in ("code", "source", "source_code", "plaintext"):
        val = raw.get(key)
        if isinstance(val, str) and val:
            return _unwrap_html_pre(val)
    return ""


def _extract_submission_id(raw: Dict[str, Any]) -> str:
    for key in ("id", "submission_id", "solution_id", "solutionId"):
        val = str(raw.get(key) or "").strip()
        if val:
            return val
    return ""


def _extract_problem_id(raw: Dict[str, Any]) -> str:
    for key in ("problemCode", "problem_code", "problem_slug", "problem_id"):
        val = str(raw.get(key) or "").strip()
        if val:
            return sanitize_component(val, fallback="unknown")
    return ""


def _extract_title(raw: Dict[str, Any]) -> Optional[str]:
    for key in ("problemName", "problem_name", "problem_title", "title"):
        val = str(raw.get(key) or "").strip()
        if val:
            return val
    return None


class CodeChefExportClient:
    """Offline CodeChef client backed by a browser-exported JSON file."""

    def __init__(self, handle: str, export_path: Path) -> None:
        self.handle = (handle or "").strip()
        if not self.handle:
            raise ValueError("A CodeChef username/handle is required")
        path = Path(export_path).expanduser()
        if not path.is_file():
            raise CodeChefExportError("CodeChef export file not found: %s" % path)
        try:
            if path.suffix.lower() == ".gz":
                with gzip.open(path, "rt", encoding="utf-8") as gz_handle:
                    payload = json.load(gz_handle)
            else:
                payload = json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError, EOFError) as error:
            raise CodeChefExportError(
                "Cannot read CodeChef export JSON: %s" % type(error).__name__
            ) from None

        if isinstance(payload, list):
            self._file_handle = None
            raw_items = payload
        elif isinstance(payload, dict):
            self._file_handle = payload.get("handle") or payload.get("username")
            raw_items = payload.get("submissions")
            if raw_items is None:
                raw_items = payload.get("content")
        else:
            raise CodeChefExportError("Unexpected CodeChef export JSON format")

        if not isinstance(raw_items, list):
            raise CodeChefExportError("CodeChef export JSON is missing submissions list")
        self._items = [item for item in raw_items if isinstance(item, dict)]

    def verify_handle(self) -> str:
        if (
            isinstance(self._file_handle, str)
            and self._file_handle.strip()
            and self._file_handle.strip().lower() != self.handle.lower()
        ):
            raise CodeChefExportError(
                "CodeChef export belongs to %r, expected %r"
                % (self._file_handle.strip(), self.handle)
            )
        return self.handle

    def fetch_submissions_page(
        self,
        offset: int = 0,
        limit: int = CODECHEF_DEFAULT_PAGE_SIZE,
    ) -> Tuple[List[Dict[str, Any]], bool]:
        if offset < 0:
            raise ValueError("offset must be non-negative")
        if limit <= 0:
            raise ValueError("limit must be positive")
        batch = self._items[offset : offset + limit]
        has_next = (offset + limit) < len(self._items)
        return batch, has_next


def iter_submission_pages(
    client: CodeChefExportClient,
    max_pages: int = 0,
    page_size: int = CODECHEF_DEFAULT_PAGE_SIZE,
    stop_at_submission_id: Optional[int] = None,
) -> Iterator[Tuple[int, List[Dict[str, Any]]]]:
    offset = 0
    pages = 0
    while True:
        if max_pages and pages >= max_pages:
            return
        batch, has_next = client.fetch_submissions_page(offset=offset, limit=page_size)
        yield offset, batch
        pages += 1
        if not has_next or not batch:
            return
        if stop_at_submission_id is not None:
            numeric = [
                value
                for value in (_int_id(_extract_submission_id(item)) for item in batch)
                if value is not None
            ]
            if numeric and max(numeric) <= stop_at_submission_id:
                return
        offset += len(batch)


def is_accepted(raw: Dict[str, Any]) -> bool:
    """A submission is accepted when result/status is AC or Accepted."""
    for key in ("result", "status", "verdict"):
        val = str(raw.get(key) or "").strip().lower()
        if val in ("ac", "accepted") or val.startswith("ac "):
            return True
    return False


@dataclass
class ParsedCodeChefSubmission:
    """Result of normalizing one raw CodeChef submission."""

    submission_id: str
    metadata: Optional[SubmissionMetadata] = None
    source: str = field(default="", repr=False)
    skip_reason: Optional[str] = None


def parse_submission(
    raw: Dict[str, Any],
    handle: str,
    retrieved_at: str,
    repo_root: Path,
) -> ParsedCodeChefSubmission:
    """Normalize one raw CodeChef submission into archive metadata + source."""
    submission_id = _extract_submission_id(raw)
    if not submission_id:
        return ParsedCodeChefSubmission(
            submission_id="", skip_reason="invalid_submission_id"
        )

    code = _extract_code(raw)
    if not code:
        return ParsedCodeChefSubmission(
            submission_id=submission_id, skip_reason="missing_source"
        )

    problem_id = _extract_problem_id(raw)
    if not problem_id:
        return ParsedCodeChefSubmission(
            submission_id=submission_id, skip_reason="missing_problem_id"
        )

    language = str(
        raw.get("language") or raw.get("lang") or raw.get("programming_language") or ""
    ).strip()
    extension = extension_for_language(language)
    if extension is None:
        return ParsedCodeChefSubmission(
            submission_id=submission_id, skip_reason="unsupported_language"
        )

    path = build_submission_path(
        platform="codechef",
        problem_id=problem_id,
        submission_id=submission_id,
        extension=extension,
        repo_root=repo_root,
    )

    contest_code = str(raw.get("contestCode") or raw.get("contest_code") or "").strip()
    if contest_code and contest_code.upper() != "PRACTICE":
        problem_url = "%s/%s/problems/%s" % (CODECHEF_BASE_URL, contest_code, problem_id)
    else:
        problem_url = "%s/problems/%s" % (CODECHEF_BASE_URL, problem_id)
    submission_url = "%s/viewsolution/%s" % (CODECHEF_BASE_URL, submission_id)

    verdict = str(raw.get("result") or raw.get("status") or raw.get("verdict") or "AC").strip()

    metadata = SubmissionMetadata(
        platform="codechef",
        account_handle=handle,
        submission_id=submission_id,
        problem_id=problem_id,
        language=language,
        verdict=verdict,
        source_path=relative_path(path, repo_root),
        source_sha256=hashlib.sha256(code.encode("utf-8")).hexdigest(),
        import_method=CODECHEF_IMPORT_METHOD,
        retrieved_at=retrieved_at,
        problem_title=_extract_title(raw),
        submitted_at=_iso_timestamp(
            raw.get("date") or raw.get("submitted_at") or raw.get("created_at")
        ),
        problem_url=problem_url,
        submission_url=submission_url,
    )
    return ParsedCodeChefSubmission(
        submission_id=submission_id, metadata=metadata, source=code
    )


def run_codechef_import(
    handle: str,
    client: CodeChefExportClient,
    repo_root: Path,
    manifest_dir: Path,
    dry_run: bool = False,
    max_pages: int = 0,
    page_size: int = CODECHEF_DEFAULT_PAGE_SIZE,
    full_rescan: bool = False,
    now: Optional[datetime] = None,
) -> ImportReport:
    """
    Run one CodeChef submission import (or dry run) and return counters.

    Writes accepted submissions to ``submissions/codechef/<problem-code>/<id>.<ext>``
    and persists metadata to ``data/submissions/codechef.json``.
    """
    if max_pages < 0:
        raise ValueError("max_pages must be zero or positive")
    if page_size <= 0:
        raise ValueError("page_size must be positive")

    platform = "codechef"
    repo_root = Path(repo_root)
    manifest_dir = Path(manifest_dir)
    manifest_file = manifest_path(manifest_dir, platform)
    now_utc = now or datetime.now(timezone.utc)
    if now_utc.tzinfo is None:
        now_utc = now_utc.replace(tzinfo=timezone.utc)
    retrieved_at = _iso_now(now_utc)

    if manifest_file.exists():
        manifest = load_manifest(manifest_file, platform)
        stored_handle = manifest.get("account_handle")
        if stored_handle and str(stored_handle).lower() != handle.lower():
            raise ManifestError(
                "Manifest %s belongs to handle %r, expected %r"
                % (manifest_file, stored_handle, handle)
            )
    else:
        manifest = empty_manifest(platform, handle, now_utc)

    known_ids: Set[str] = existing_submission_ids(manifest)
    manifest_by_id = {
        str(entry.get("submission_id")): entry
        for entry in manifest.get("submissions", [])
        if entry.get("submission_id") is not None
    }
    checkpoint_before = highest_submission_id(manifest)
    history_complete = is_history_complete(manifest)
    unresolved = unresolved_submissions(manifest)

    incremental = (
        checkpoint_before is not None and history_complete and not full_rescan
    )
    mode = "incremental" if incremental else "full"
    stop_at = checkpoint_before if incremental else None

    report = ImportReport(
        platform=platform,
        account_handle=handle,
        dry_run=dry_run,
        mode=mode,
        checkpoint_before=checkpoint_before,
        checkpoint_after=checkpoint_before,
        unresolved_before=len(unresolved),
    )

    client.verify_handle()

    seen_ids: Set[str] = set()
    new_entries: List[SubmissionMetadata] = []
    adopted_entries: List[SubmissionMetadata] = []
    pending_unresolved: Dict[str, Dict[str, Any]] = {}
    resolved_ids: Set[str] = set()
    reached_end = False

    def note_unresolved(raw: Dict[str, Any], reason: str) -> None:
        submission_id = _extract_submission_id(raw)
        if not submission_id:
            return
        entry: Dict[str, Any] = {"reason": reason}
        problem_id = _extract_problem_id(raw)
        language = str(
            raw.get("language") or raw.get("lang") or raw.get("programming_language") or ""
        ).strip()
        if problem_id:
            entry["problem_id"] = problem_id
        if language:
            entry["language"] = language
        pending_unresolved[submission_id] = entry

    for _offset, batch in iter_submission_pages(
        client,
        max_pages=max_pages,
        page_size=page_size,
        stop_at_submission_id=stop_at,
    ):
        report.pages_fetched += 1
        report.submissions_seen += len(batch)
        if len(batch) < page_size:
            reached_end = True

        for raw in batch:
            submission_id = _extract_submission_id(raw)
            if not submission_id:
                report.invalid_submission_id += 1
                continue
            if not is_accepted(raw):
                report.rejected += 1
                continue

            report.accepted += 1

            if submission_id in known_ids:
                resolved_ids.add(submission_id)
                archived = manifest_by_id.get(submission_id) or {}
                incoming = _extract_code(raw)
                incoming_hash = (
                    hashlib.sha256(incoming.encode("utf-8")).hexdigest()
                    if incoming
                    else None
                )
                recorded_hash = archived.get("source_sha256")
                archived_path = repo_root / str(archived.get("source_path") or "")
                try:
                    actual_hash = (
                        hashlib.sha256(archived_path.read_bytes()).hexdigest()
                        if archived_path.is_file()
                        else None
                    )
                except OSError:
                    actual_hash = None

                if recorded_hash and actual_hash and recorded_hash != actual_hash:
                    report.integrity_failures += 1
                    report.collisions += 1
                    report.errors.append(
                        "Submission %s archive hash does not match its manifest record"
                        % submission_id
                    )
                elif (
                    incoming_hash
                    and recorded_hash
                    and actual_hash
                    and incoming_hash == recorded_hash == actual_hash
                ):
                    report.existing += 1
                    report.confirmed_duplicates += 1
                elif incoming_hash is None:
                    report.existing += 1
                else:
                    report.collisions += 1
                    report.errors.append(
                        "Submission %s conflicts with its archived content"
                        % submission_id
                    )
                continue

            if submission_id in seen_ids:
                report.duplicates += 1
                continue
            seen_ids.add(submission_id)

            try:
                parsed = parse_submission(raw, handle, retrieved_at, repo_root)
            except (OSError, ValueError) as error:
                report.retrieval_failures += 1
                report.errors.append(
                    "Submission %s could not be normalized (%s)"
                    % (submission_id, type(error).__name__)
                )
                continue

            if parsed.skip_reason == "missing_source":
                report.missing_source += 1
                note_unresolved(raw, "missing_source")
                continue
            if parsed.skip_reason == "unsupported_language":
                report.unsupported_language += 1
                note_unresolved(raw, "unsupported_language")
                continue
            if parsed.skip_reason == "missing_problem_id":
                report.missing_problem_id += 1
                note_unresolved(raw, "missing_problem_id")
                continue
            if parsed.skip_reason == "invalid_submission_id" or parsed.metadata is None:
                report.invalid_submission_id += 1
                note_unresolved(raw, "invalid_submission_id")
                continue

            metadata = parsed.metadata
            target = repo_root / metadata.source_path

            if target.exists():
                try:
                    existing_digest = hashlib.sha256(target.read_bytes()).hexdigest()
                except OSError:
                    report.retrieval_failures += 1
                    report.errors.append(
                        "Submission %s target could not be inspected" % submission_id
                    )
                    continue
                if existing_digest == metadata.source_sha256:
                    adopted_entries.append(metadata)
                    report.existing += 1
                    resolved_ids.add(submission_id)
                else:
                    report.collisions += 1
                    note_unresolved(raw, "collision")
                    report.errors.append(
                        "Submission %s collides with an existing file; left untouched"
                        % submission_id
                    )
                continue

            if dry_run:
                report.importable += 1
                continue

            target.parent.mkdir(parents=True, exist_ok=True)
            with open(target, "w", encoding="utf-8", newline="") as handle_out:
                handle_out.write(parsed.source)

            written_digest = hashlib.sha256(target.read_bytes()).hexdigest()
            if written_digest != metadata.source_sha256:
                report.integrity_failures += 1
                try:
                    target.unlink()
                except OSError:
                    pass
                raise CodeChefError(
                    "Integrity check failed for submission %s" % submission_id
                )

            new_entries.append(metadata)
            resolved_ids.add(submission_id)
            report.imported += 1

    history_complete_after = history_complete or reached_end
    report.reached_history_end = history_complete_after

    archived_ids = set(known_ids)
    archived_ids.update(entry.submission_id for entry in new_entries)
    archived_ids.update(entry.submission_id for entry in adopted_entries)
    numeric_ids = []
    for value in archived_ids:
        parsed_id = _int_id(value)
        if parsed_id is not None:
            numeric_ids.append(parsed_id)
    checkpoint_after = max(numeric_ids) if numeric_ids else checkpoint_before

    unresolved_changed = False
    for submission_id in sorted(resolved_ids):
        if unresolved.pop(submission_id, None) is not None:
            unresolved_changed = True
            report.unresolved_resolved += 1

    for submission_id, info in sorted(pending_unresolved.items()):
        existing_entry = unresolved.get(submission_id) or {}
        entry: Dict[str, Any] = {
            "reason": info["reason"],
            "attempts": int(existing_entry.get("attempts") or 0) + 1,
            "last_attempt": retrieved_at,
        }
        if info.get("problem_id"):
            entry["problem_id"] = info["problem_id"]
        if info.get("language"):
            entry["language"] = info["language"]
        if entry != existing_entry:
            unresolved_changed = True
        unresolved[submission_id] = entry

    report.unresolved_recorded = len(pending_unresolved)
    report.unresolved_total = len(unresolved)
    report.full_history_completed = reached_end

    if dry_run:
        return report

    report.checkpoint_after = checkpoint_after
    sync_changed = (
        checkpoint_after != checkpoint_before
        or history_complete_after != history_complete
    )
    if new_entries or adopted_entries or sync_changed or unresolved_changed:
        merged = merge_submissions(manifest, list(new_entries) + list(adopted_entries))
        merged = update_unresolved(merged, unresolved)
        updated = update_sync_state(
            merged,
            checkpoint=checkpoint_after,
            history_complete=history_complete_after,
            now=now_utc,
            full_scan_completed=reached_end,
        )
        save_manifest(updated, manifest_file)

    return report
