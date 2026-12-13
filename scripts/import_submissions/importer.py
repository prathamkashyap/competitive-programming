"""
Import orchestration.

Retrieves submissions through a platform connector, filters accepted
submissions, validates source, deduplicates, writes source files in the runner
workspace, and updates the metadata manifest and incremental checkpoint.
"""

import hashlib
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Callable, Dict, List, Optional, Set

from .codeforces import (
    CodeforcesClient,
    CodeforcesSourceAccessError,
    has_source,
    is_accepted,
    iter_status_pages,
    parse_submission,
)
from .manifest import (
    ManifestError,
    empty_manifest,
    existing_submission_ids,
    highest_submission_id,
    is_history_complete,
    load_manifest,
    manifest_path,
    merge_submissions,
    periodic_rescan_due,
    save_manifest,
    unresolved_due_ids,
    unresolved_submissions,
    update_sync_state,
    update_unresolved,
)
from .models import SubmissionMetadata
from .platforms import require_source_import_supported
from .reporting import ImportReport


class ImportIntegrityError(Exception):
    """Raised when a written source file does not match its recorded hash."""


class ImportValidationError(Exception):
    """Raised when imported source fails validation before publication."""


def _problem_id_hint(raw: Dict[str, Any]) -> Optional[str]:
    problem = raw.get("problem") if isinstance(raw.get("problem"), dict) else {}
    contest_id = problem.get("contestId", raw.get("contestId"))
    index = problem.get("index")
    if contest_id is not None and index:
        return "%s%s" % (contest_id, index)
    if problem.get("problemsetName") and index:
        return "%s-%s" % (problem.get("problemsetName"), index)
    return None


def _language_hint(raw: Dict[str, Any]) -> Optional[str]:
    value = raw.get("programmingLanguage")
    return str(value) if isinstance(value, str) and value else None


def _iso_now(now: Optional[datetime] = None) -> str:
    moment = now or datetime.now(timezone.utc)
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc).isoformat()


def run_import(
    platform: str,
    handle: str,
    client: CodeforcesClient,
    repo_root: Path,
    manifest_dir: Path,
    dry_run: bool,
    max_pages: int,
    page_size: int = 100,
    full_rescan: bool = False,
    now: Optional[datetime] = None,
    validate_fn: Optional[Callable[[Path, Path], Any]] = None,
    retry_unresolved_after_days: int = 7,
    rescan_unresolved: Optional[bool] = None,
    full_rescan_after_days: int = 30,
) -> ImportReport:
    """
    Run one import (or dry run) and return counters.

    Dry runs never write source files, manifests, or checkpoints. Real imports
    write source files first, verify their hashes, and only then persist the
    manifest and checkpoint.
    """
    require_source_import_supported(platform)
    if max_pages < 0:
        raise ValueError("max_pages must be zero or positive")
    if page_size <= 0:
        raise ValueError("page_size must be positive")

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
        manifest = empty_manifest(platform, handle, now)

    known_ids: Set[str] = existing_submission_ids(manifest)
    manifest_by_id = {
        str(entry.get("submission_id")): entry
        for entry in manifest.get("submissions", [])
        if entry.get("submission_id") is not None
    }
    checkpoint_before = highest_submission_id(manifest)
    history_complete = is_history_complete(manifest)
    last_full_scan_before = (manifest.get("sync") or {}).get("last_full_scan")

    unresolved = unresolved_submissions(manifest)
    due_ids = unresolved_due_ids(unresolved, now_utc, retry_unresolved_after_days)
    rescan = rescan_unresolved if rescan_unresolved is not None else bool(due_ids)
    periodic_due = periodic_rescan_due(manifest, now_utc, full_rescan_after_days)

    incremental = (
        checkpoint_before is not None
        and history_complete
        and not full_rescan
        and not rescan
        and not periodic_due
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
        unresolved_due=len(due_ids),
        rescan_unresolved=rescan,
        periodic_rescan=periodic_due,
    )

    client.verify_handle()

    seen_ids: Set[str] = set()
    new_entries: List[SubmissionMetadata] = []
    adopted_entries: List[SubmissionMetadata] = []
    pending_unresolved: Dict[str, Dict[str, Any]] = {}
    resolved_ids: Set[str] = set()
    reached_end = False
    source_access_checked = False

    def note_unresolved(raw: Dict[str, Any], reason: str) -> None:
        submission_id = str(raw.get("id") or "").strip()
        if not submission_id:
            return
        entry: Dict[str, Any] = {"reason": reason}
        problem_id = _problem_id_hint(raw)
        language = _language_hint(raw)
        if problem_id:
            entry["problem_id"] = problem_id
        if language:
            entry["language"] = language
        pending_unresolved[submission_id] = entry

    for _from_index, batch in iter_status_pages(
        client,
        max_pages=max_pages,
        page_size=page_size,
        stop_at_submission_id=stop_at,
    ):
        report.pages_fetched += 1
        report.submissions_seen += len(batch)
        if len(batch) < page_size:
            reached_end = True

        accepted_in_page = [item for item in batch if is_accepted(item)]
        if not source_access_checked and accepted_in_page:
            source_access_checked = True
            if not any(has_source(item) for item in accepted_in_page):
                raise CodeforcesSourceAccessError(
                    "Codeforces returned no source code for accepted submissions; "
                    "includeSources is only available for the authenticated "
                    "account owner"
                )

        for raw in batch:
            submission_id = str(raw.get("id") or "").strip()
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
                incoming = raw.get("source")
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
                        "Submission %s archive hash does not match its manifest "
                        "record (recorded=%s, archived=%s)"
                        % (
                            submission_id,
                            str(recorded_hash)[:12],
                            str(actual_hash)[:12],
                        )
                    )
                elif incoming_hash is None:
                    report.existing += 1
                    report.errors.append(
                        "Submission %s is archived but the incoming source was unavailable"
                        % submission_id
                    )
                elif (
                    recorded_hash
                    and actual_hash
                    and incoming_hash == recorded_hash == actual_hash
                ):
                    report.existing += 1
                    report.confirmed_duplicates += 1
                else:
                    report.collisions += 1
                    report.errors.append(
                        "Submission %s conflicts with its archived content; archive "
                        "preserved (recorded=%s, archived=%s, incoming=%s)"
                        % (
                            submission_id,
                            str(recorded_hash or "none")[:12],
                            str(actual_hash or "none")[:12],
                            str(incoming_hash or "none")[:12],
                        )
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
                raise ImportIntegrityError(
                    "Integrity check failed for submission %s" % submission_id
                )

            new_entries.append(metadata)
            resolved_ids.add(submission_id)
            report.imported += 1

    if not dry_run and validate_fn is not None:
        validation = validate_fn(repo_root, manifest_dir)
        if hasattr(validation, "to_dict"):
            report.validation_summary = validation.to_dict()
        elif isinstance(validation, dict):
            report.validation_summary = validation

        failed = int(getattr(validation, "failed", 0) or 0)
        stale = list(getattr(validation, "stale_manifest_references", []) or [])
        if failed:
            raise ImportValidationError(
                "Source validation failed for %d file(s)" % failed
            )
        if stale:
            raise ImportValidationError("Submission manifest verification failed")

    history_complete_after = history_complete or reached_end
    report.reached_history_end = history_complete_after

    archived_ids = set(known_ids)
    archived_ids.update(entry.submission_id for entry in new_entries)
    archived_ids.update(entry.submission_id for entry in adopted_entries)
    numeric_ids = []
    for value in archived_ids:
        try:
            numeric_ids.append(int(value))
        except (TypeError, ValueError):
            continue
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
    report.timestamp_update_prepared = reached_end and (
        retrieved_at != last_full_scan_before
    )

    if dry_run:
        return report

    report.checkpoint_after = checkpoint_after
    sync_changed = (
        checkpoint_after != checkpoint_before
        or history_complete_after != history_complete
        or report.timestamp_update_prepared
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
        report.timestamp_persisted = report.timestamp_update_prepared

    return report
