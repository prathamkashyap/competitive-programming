"""
HackerRank submission source importer (account-data archive or browser export).

Imports accepted HackerRank submissions from an official HackerRank account-data
archive (``<username>_data.json.gz`` / ``.json``) or a browser-exported JSON file
into ``submissions/hackerrank/<challenge-slug>/<submission-id>.<ext>`` and
records metadata in ``data/submissions/hackerrank.json``.
"""

import gzip
import hashlib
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

HACKERRANK_BASE_URL = "https://www.hackerrank.com"
HACKERRANK_DEFAULT_PAGE_SIZE = 100
HACKERRANK_REST_IMPORT_METHOD = "hackerrank.rest.submissions.export"
HACKERRANK_ARCHIVE_IMPORT_METHOD = "hackerrank.account.data.export"
_NON_SLUG_CHARS = re.compile(r"[^a-z0-9]+")


class HackerRankError(Exception):
    """Base class for HackerRank importer errors."""


class HackerRankExportError(HackerRankError):
    """Raised when the exported HackerRank archive/JSON is missing or malformed."""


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


def _slugify_title(title: str) -> str:
    slug = _NON_SLUG_CHARS.sub("-", title.strip().lower()).strip("-")
    return sanitize_component(slug, fallback="unknown")


def _extract_slug(raw: Dict[str, Any]) -> str:
    challenge = raw.get("challenge")
    if isinstance(challenge, dict):
        slug = str(challenge.get("slug") or "").strip()
        if slug:
            return slug
    for key in ("challenge_slug", "slug", "problem_slug"):
        val = str(raw.get(key) or "").strip()
        if val:
            return val
    if isinstance(challenge, str) and challenge.strip():
        return _slugify_title(challenge)
    return ""


def _extract_title(raw: Dict[str, Any]) -> Optional[str]:
    challenge = raw.get("challenge")
    if isinstance(challenge, dict):
        name = str(challenge.get("name") or "").strip()
        if name:
            return name
    if isinstance(challenge, str) and challenge.strip():
        return challenge.strip()
    for key in ("challenge_name", "name", "title"):
        val = str(raw.get(key) or "").strip()
        if val:
            return val
    return None


def _is_archive_format(raw: Dict[str, Any]) -> bool:
    return raw.get("id") is None and "score" in raw and isinstance(raw.get("challenge"), str)


def _extract_submission_id(raw: Dict[str, Any]) -> str:
    explicit_id = str(raw.get("id") or "").strip()
    if explicit_id:
        return explicit_id
    if _is_archive_format(raw):
        code = raw.get("code")
        challenge = str(raw.get("challenge") or "").strip()
        language = str(raw.get("language") or "").strip()
        contest = str(raw.get("contest") or "").strip()
        if isinstance(code, str) and code and challenge:
            digest = hashlib.sha256(
                f"{contest}\0{challenge}\0{language}\0{code}".encode("utf-8")
            ).hexdigest()[:12]
            return f"hr-{digest}"
    return ""


def _verdict_label(raw: Dict[str, Any]) -> str:
    status = str(raw.get("status") or "").strip()
    if status:
        return status
    score = raw.get("score")
    if isinstance(score, (int, float)) and float(score) >= 1.0:
        return "Accepted"
    return ""


class HackerRankExportClient:
    """Offline HackerRank client backed by an account-data archive or JSON export."""

    def __init__(self, handle: str, export_path: Path) -> None:
        self.handle = (handle or "").strip()
        if not self.handle:
            raise ValueError("A HackerRank username/handle is required")
        path = Path(export_path).expanduser()
        if not path.is_file():
            raise HackerRankExportError("HackerRank export file not found: %s" % path)
        try:
            if path.suffix.lower() == ".gz":
                with gzip.open(path, "rt", encoding="utf-8") as gz_handle:
                    payload = json.load(gz_handle)
            else:
                payload = json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError, EOFError) as error:
            raise HackerRankExportError(
                "Cannot read HackerRank export JSON: %s" % type(error).__name__
            ) from None

        if isinstance(payload, list):
            self._file_handle = None
            raw_items = payload
        elif isinstance(payload, dict):
            self._file_handle = payload.get("handle") or payload.get("username")
            raw_items = payload.get("submissions")
            if raw_items is None:
                raw_items = payload.get("models")
        else:
            raise HackerRankExportError("Unexpected HackerRank export JSON format")

        if not isinstance(raw_items, list):
            raise HackerRankExportError("HackerRank export JSON is missing submissions list")
        self._items = [item for item in raw_items if isinstance(item, dict)]

    def verify_handle(self) -> str:
        if (
            isinstance(self._file_handle, str)
            and self._file_handle.strip()
            and self._file_handle.strip().lower() != self.handle.lower()
        ):
            raise HackerRankExportError(
                "HackerRank export belongs to %r, expected %r"
                % (self._file_handle.strip(), self.handle)
            )
        return self.handle

    def fetch_submissions_page(
        self,
        offset: int = 0,
        limit: int = HACKERRANK_DEFAULT_PAGE_SIZE,
    ) -> Tuple[List[Dict[str, Any]], bool]:
        if offset < 0:
            raise ValueError("offset must be non-negative")
        if limit <= 0:
            raise ValueError("limit must be positive")
        batch = self._items[offset : offset + limit]
        has_next = (offset + limit) < len(self._items)
        return batch, has_next


def iter_submission_pages(
    client: HackerRankExportClient,
    max_pages: int = 0,
    page_size: int = HACKERRANK_DEFAULT_PAGE_SIZE,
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
                for value in (_int_id(item.get("id")) for item in batch)
                if value is not None
            ]
            if numeric and max(numeric) <= stop_at_submission_id:
                return
        offset += len(batch)


def is_accepted(raw: Dict[str, Any]) -> bool:
    """
    A submission is accepted when ``status == 'Accepted'`` (REST export) or
    when ``status`` is absent and ``score >= 1.0`` (official account archive).
    """
    status = str(raw.get("status") or "").strip()
    if status:
        return status == "Accepted"
    score = raw.get("score")
    return isinstance(score, (int, float)) and float(score) >= 1.0


@dataclass
class ParsedHackerRankSubmission:
    """Result of normalizing one raw HackerRank submission."""

    submission_id: str
    metadata: Optional[SubmissionMetadata] = None
    source: str = field(default="", repr=False)
    skip_reason: Optional[str] = None


def parse_submission(
    raw: Dict[str, Any],
    handle: str,
    retrieved_at: str,
    repo_root: Path,
) -> ParsedHackerRankSubmission:
    """Normalize one raw HackerRank submission into archive metadata + source."""
    submission_id = _extract_submission_id(raw)
    if not submission_id:
        return ParsedHackerRankSubmission(
            submission_id="", skip_reason="invalid_submission_id"
        )

    code = raw.get("code")
    if not isinstance(code, str) or not code:
        return ParsedHackerRankSubmission(
            submission_id=submission_id, skip_reason="missing_source"
        )

    slug = _extract_slug(raw)
    if not slug:
        return ParsedHackerRankSubmission(
            submission_id=submission_id, skip_reason="missing_problem_id"
        )

    language = str(raw.get("language") or "").strip()
    extension = extension_for_language(language)
    if extension is None:
        return ParsedHackerRankSubmission(
            submission_id=submission_id, skip_reason="unsupported_language"
        )

    path = build_submission_path(
        platform="hackerrank",
        problem_id=slug,
        submission_id=submission_id,
        extension=extension,
        repo_root=repo_root,
    )

    archive_mode = _is_archive_format(raw)
    if archive_mode:
        contest_name = str(raw.get("contest") or "Master").strip()
        problem_url = (
            "%s/challenges/%s/problem" % (HACKERRANK_BASE_URL, slug)
            if contest_name.lower() == "master"
            else None
        )
        submission_url = None
        import_method = HACKERRANK_ARCHIVE_IMPORT_METHOD
    else:
        contest_slug = str(raw.get("contest_slug") or "master").strip() or "master"
        if contest_slug == "master":
            problem_url = "%s/challenges/%s/problem" % (HACKERRANK_BASE_URL, slug)
            submission_url = "%s/challenges/%s/submissions/code/%s" % (
                HACKERRANK_BASE_URL,
                slug,
                submission_id,
            )
        else:
            problem_url = "%s/contests/%s/challenges/%s" % (
                HACKERRANK_BASE_URL,
                contest_slug,
                slug,
            )
            submission_url = "%s/contests/%s/challenges/%s/submissions/code/%s" % (
                HACKERRANK_BASE_URL,
                contest_slug,
                slug,
                submission_id,
            )
        import_method = HACKERRANK_REST_IMPORT_METHOD

    metadata = SubmissionMetadata(
        platform="hackerrank",
        account_handle=handle,
        submission_id=submission_id,
        problem_id=slug,
        language=language,
        verdict=_verdict_label(raw),
        source_path=relative_path(path, repo_root),
        source_sha256=hashlib.sha256(code.encode("utf-8")).hexdigest(),
        import_method=import_method,
        retrieved_at=retrieved_at,
        problem_title=_extract_title(raw),
        submitted_at=_iso_timestamp(raw.get("created_at")),
        problem_url=problem_url,
        submission_url=submission_url,
    )
    return ParsedHackerRankSubmission(
        submission_id=submission_id, metadata=metadata, source=code
    )


def run_hackerrank_import(
    handle: str,
    client: HackerRankExportClient,
    repo_root: Path,
    manifest_dir: Path,
    dry_run: bool = False,
    max_pages: int = 0,
    page_size: int = HACKERRANK_DEFAULT_PAGE_SIZE,
    full_rescan: bool = False,
    now: Optional[datetime] = None,
) -> ImportReport:
    """
    Run one HackerRank submission import (or dry run) and return counters.

    Writes accepted submissions to ``submissions/hackerrank/<slug>/<id>.<ext>``
    and persists metadata to ``data/submissions/hackerrank.json``.
    """
    if max_pages < 0:
        raise ValueError("max_pages must be zero or positive")
    if page_size <= 0:
        raise ValueError("page_size must be positive")

    platform = "hackerrank"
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
        slug = _extract_slug(raw)
        language = str(raw.get("language") or "").strip()
        if slug:
            entry["problem_id"] = slug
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
                incoming = raw.get("code")
                incoming_hash = (
                    hashlib.sha256(incoming.encode("utf-8")).hexdigest()
                    if isinstance(incoming, str) and incoming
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
                raise HackerRankError(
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
