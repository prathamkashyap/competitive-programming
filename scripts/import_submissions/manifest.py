"""
Submission manifest and incremental checkpoint storage.

Manifests live under ``data/submissions/<platform>.json`` and contain metadata
only. Source code must never be written into a manifest.
"""

import hashlib
import json
import os
import stat
import tempfile
from datetime import datetime, timedelta, timezone
from pathlib import Path, PurePosixPath
from typing import Any, Dict, Iterable, Optional, Set

from .languages import extension_for_language

from .models import SubmissionMetadata

SCHEMA_VERSION = 1
_FORBIDDEN_KEYS = {"source", "source_code", "code", "content"}


class ManifestError(Exception):
    """Raised when a manifest is malformed or belongs to another platform."""


def manifest_path(manifest_dir: Path, platform: str) -> Path:
    """Return the manifest path for a platform."""
    return Path(manifest_dir) / ("%s.json" % platform)


def empty_manifest(platform: str, account_handle: str, now: Optional[datetime] = None) -> Dict[str, Any]:
    """Create an empty manifest document."""
    timestamp = _iso_now(now)
    return {
        "platform": platform,
        "account_handle": account_handle,
        "schema_version": SCHEMA_VERSION,
        "generated_at": timestamp,
        "sync": {
            "highest_submission_id": None,
            "history_complete": False,
            "last_full_scan": None,
            "updated_at": timestamp,
        },
        "submissions": [],
        "unresolved": {},
    }


def load_manifest(path: Path, platform: Optional[str] = None) -> Dict[str, Any]:
    """Load and validate a manifest document."""
    path = Path(path)
    if not path.exists():
        raise ManifestError("Manifest does not exist: %s" % path)
    try:
        with open(path, "r", encoding="utf-8") as handle:
            data = json.load(handle)
    except (OSError, ValueError) as exc:
        raise ManifestError("Cannot read manifest %s: %s" % (path, exc)) from None

    if not isinstance(data, dict):
        raise ManifestError("Manifest %s is not a JSON object" % path)
    if platform is not None and data.get("platform") != platform:
        raise ManifestError(
            "Manifest %s belongs to platform %r, expected %r"
            % (path, data.get("platform"), platform)
        )
    if not isinstance(data.get("submissions", []), list):
        raise ManifestError("Manifest %s has an invalid submissions list" % path)

    for entry in data.get("submissions", []):
        if not isinstance(entry, dict):
            raise ManifestError("Manifest %s contains a non-object submission" % path)
        forbidden = _FORBIDDEN_KEYS.intersection(entry)
        if forbidden:
            raise ManifestError(
                "Manifest %s contains forbidden source fields: %s"
                % (path, ", ".join(sorted(forbidden)))
            )

    unresolved = data.get("unresolved", {})
    if not isinstance(unresolved, dict):
        raise ManifestError("Manifest %s has an invalid unresolved object" % path)
    for submission_id, entry in unresolved.items():
        if not isinstance(entry, dict):
            raise ManifestError(
                "Manifest %s has a non-object unresolved submission" % path
            )
        forbidden = _FORBIDDEN_KEYS.intersection(entry)
        if forbidden:
            raise ManifestError(
                "Manifest %s contains forbidden source fields in unresolved %s: %s"
                % (path, submission_id, ", ".join(sorted(forbidden)))
            )
    return data


def existing_submission_ids(manifest: Dict[str, Any]) -> Set[str]:
    """Return submission IDs already archived in a manifest."""
    return {
        str(entry.get("submission_id"))
        for entry in manifest.get("submissions", [])
        if entry.get("submission_id") is not None
    }


def _numeric_id(value: Any) -> Optional[int]:
    try:
        return int(str(value))
    except (TypeError, ValueError):
        return None


def submission_sort_key(value: Any):
    """Sort numeric submission IDs before non-numeric ones."""
    numeric = _numeric_id(value)
    if numeric is None:
        return (1, str(value))
    return (0, numeric)


def unresolved_submissions(manifest: Dict[str, Any]) -> Dict[str, Dict[str, Any]]:
    """Return unresolved submission entries from a manifest."""
    value = manifest.get("unresolved")
    if not isinstance(value, dict):
        return {}
    return {
        str(submission_id): dict(entry)
        for submission_id, entry in value.items()
        if isinstance(entry, dict)
    }


def _parse_timestamp(value: Any) -> Optional[datetime]:
    if not value:
        return None
    try:
        moment = datetime.fromisoformat(str(value).replace("Z", "+00:00"))
    except ValueError:
        return None
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment


def unresolved_due_ids(
    unresolved: Dict[str, Dict[str, Any]],
    now: datetime,
    retry_after_days: int,
) -> list:
    """Return unresolved submission IDs whose retry interval has elapsed."""
    if now.tzinfo is None:
        now = now.replace(tzinfo=timezone.utc)
    interval = timedelta(days=max(0, int(retry_after_days)))
    due = []
    for submission_id in sorted(unresolved, key=submission_sort_key):
        last_attempt = _parse_timestamp(unresolved[submission_id].get("last_attempt"))
        if last_attempt is None or last_attempt > now or (now - last_attempt) >= interval:
            due.append(submission_id)
    return due


def update_unresolved(
    manifest: Dict[str, Any],
    unresolved: Dict[str, Dict[str, Any]],
) -> Dict[str, Any]:
    """Return a manifest with deterministic unresolved entries."""
    updated = dict(manifest)
    updated["unresolved"] = {
        key: unresolved[key] for key in sorted(unresolved, key=submission_sort_key)
    }
    return updated


def highest_submission_id(manifest: Dict[str, Any]) -> Optional[int]:
    """Return the highest archived submission ID, if any."""
    sync = manifest.get("sync") or {}
    stored = _numeric_id(sync.get("highest_submission_id"))
    if stored is not None:
        return stored
    ids = [_numeric_id(entry.get("submission_id")) for entry in manifest.get("submissions", [])]
    numeric = [value for value in ids if value is not None]
    return max(numeric) if numeric else None


def is_history_complete(manifest: Dict[str, Any]) -> bool:
    """True when a previous import scanned the full submission history."""
    return bool((manifest.get("sync") or {}).get("history_complete"))


def merge_submissions(
    manifest: Dict[str, Any],
    new_entries: Iterable[SubmissionMetadata],
) -> Dict[str, Any]:
    """Merge metadata entries into a manifest, deduplicating by submission ID."""
    by_id: Dict[str, Dict[str, Any]] = {}
    for entry in manifest.get("submissions", []):
        by_id[str(entry.get("submission_id"))] = entry
    for metadata in new_entries:
        by_id[metadata.submission_id] = metadata.to_dict()

    def sort_key(item: Dict[str, Any]):
        submission_id = item.get("submission_id")
        numeric = _numeric_id(submission_id)
        if numeric is None:
            return (1, str(submission_id))
        return (0, numeric)

    merged = dict(manifest)
    merged["submissions"] = sorted(by_id.values(), key=sort_key)
    return merged


def update_sync_state(
    manifest: Dict[str, Any],
    checkpoint: Optional[int],
    history_complete: bool,
    now: Optional[datetime] = None,
    full_scan_completed: bool = False,
) -> Dict[str, Any]:
    """
    Return a manifest with updated checkpoint state.

    ``last_full_scan`` advances only when a scan actually reached the end of the
    observed result set; bounded or interrupted scans preserve the prior value.
    """
    timestamp = _iso_now(now)
    previous = manifest.get("sync") or {}
    updated = dict(manifest)
    updated["generated_at"] = timestamp
    updated["sync"] = {
        "highest_submission_id": checkpoint,
        "history_complete": bool(history_complete),
        "last_full_scan": (
            timestamp if full_scan_completed else previous.get("last_full_scan")
        ),
        "updated_at": timestamp,
    }
    return updated


def periodic_rescan_due(
    manifest: Dict[str, Any],
    now: datetime,
    interval_days: int,
) -> bool:
    """
    True when a periodic full-history rescan is due.

    A non-positive interval disables periodic rescans. Manifests that are
    already marked history-complete but have no recorded full-scan timestamp are
    conservatively treated as due.
    """
    if interval_days <= 0:
        return False
    if not is_history_complete(manifest):
        return False
    if now.tzinfo is None:
        now = now.replace(tzinfo=timezone.utc)
    last_scan = _parse_timestamp((manifest.get("sync") or {}).get("last_full_scan"))
    if last_scan is None or last_scan > now:
        return True
    return (now - last_scan) >= timedelta(days=int(interval_days))


def save_manifest(manifest: Dict[str, Any], path: Path) -> None:
    """
    Atomically write a manifest.

    Writes to a temporary file in the same directory and replaces the target
    only after the full document has been serialized and validated.
    """
    path = Path(path)
    for entry in manifest.get("submissions", []):
        forbidden = _FORBIDDEN_KEYS.intersection(entry)
        if forbidden:
            raise ManifestError(
                "Refusing to write source fields into manifest: %s"
                % ", ".join(sorted(forbidden))
            )

    path.parent.mkdir(parents=True, exist_ok=True)
    payload = json.dumps(manifest, indent=2, sort_keys=True) + "\n"
    fd, tmp_name = tempfile.mkstemp(prefix=".manifest-", suffix=".json", dir=str(path.parent))
    try:
        with os.fdopen(fd, "w", encoding="utf-8") as handle:
            handle.write(payload)
            handle.flush()
            os.fsync(handle.fileno())
        os.replace(tmp_name, path)
    except Exception:
        try:
            os.unlink(tmp_name)
        except OSError:
            pass
        raise


def verify_manifests(manifest_dir: Path, repo_root: Path) -> Dict[str, Any]:
    """
    Verify submission manifests and their archived source files.

    Detects duplicate identities, duplicate paths, shared archive files,
    orphaned archive files, unsafe paths, extension/language mismatches,
    missing files and hash mismatches. Read-only: neither manifests nor
    archive files are modified. Source text is never returned or logged.
    """
    manifest_dir = Path(manifest_dir)
    repo_root = Path(repo_root)
    resolved_root = repo_root.resolve()
    result: Dict[str, Any] = {
        "manifests": 0,
        "entries": 0,
        "verified": 0,
        "missing_files": [],
        "hash_mismatches": [],
        "duplicate_identities": [],
        "duplicate_paths": [],
        "orphan_files": [],
        "unsafe_paths": [],
        "extension_mismatches": [],
        "warnings": [],
        "errors": [],
    }
    if not manifest_dir.is_dir():
        return result

    seen_identities: Dict[str, str] = {}
    seen_paths: Dict[str, str] = {}
    seen_resolved: Dict[Path, str] = {}
    referenced_paths: Set[str] = set()

    for manifest_file in sorted(manifest_dir.glob("*.json")):
        result["manifests"] += 1
        try:
            with open(manifest_file, "r", encoding="utf-8") as handle:
                data = json.load(handle)
        except (OSError, ValueError):
            result["errors"].append("%s: unreadable manifest" % manifest_file.name)
            continue
        if not isinstance(data, dict):
            result["errors"].append("%s: manifest is not an object" % manifest_file.name)
            continue

        for entry in data.get("submissions", []):
            if not isinstance(entry, dict):
                continue
            result["entries"] += 1
            submission_id = str(entry.get("submission_id") or "unknown")
            platform = str(data.get("platform") or manifest_file.stem)
            identity = "%s:%s" % (platform, submission_id)
            source_path = entry.get("source_path")

            if submission_id != "unknown":
                if identity in seen_identities:
                    result["duplicate_identities"].append(
                        "%s: submission %s/%s already appeared in %s"
                        % (
                            manifest_file.name,
                            platform,
                            submission_id,
                            seen_identities[identity],
                        )
                    )
                else:
                    seen_identities[identity] = manifest_file.name

            if not source_path:
                result["errors"].append(
                    "%s: submission %s has no source path"
                    % (manifest_file.name, submission_id)
                )
                continue

            source_path = str(source_path)
            referenced_paths.add(source_path)
            if source_path in seen_paths:
                result["duplicate_paths"].append(
                    "%s: source path %s already appeared in %s"
                    % (
                        manifest_file.name,
                        source_path,
                        seen_paths[source_path],
                    )
                )
            else:
                seen_paths[source_path] = manifest_file.name

            pure = PurePosixPath(source_path)
            unsafe = (
                pure.is_absolute()
                or ".." in pure.parts
                or "\\" in source_path
                or "\x00" in source_path
            )
            target = None if unsafe else repo_root.joinpath(*pure.parts)
            resolved = None

            if target is not None:
                try:
                    if target.is_symlink():
                        unsafe = True
                    else:
                        target.parent.resolve().relative_to(resolved_root)
                        if target.exists():
                            resolved = target.resolve(strict=True)
                            resolved.relative_to(resolved_root)
                            if not stat.S_ISREG(resolved.stat().st_mode):
                                unsafe = True
                except (OSError, RuntimeError, UnicodeError, ValueError):
                    unsafe = True

            if unsafe:
                result["unsafe_paths"].append(
                    "%s: submission %s has an unsafe source path"
                    % (manifest_file.name, submission_id)
                )
                continue

            if resolved is not None:
                previous = seen_resolved.get(resolved)
                if previous is not None and previous != source_path:
                    result["duplicate_paths"].append(
                        "%s: submissions share archive file %s"
                        % (manifest_file.name, source_path)
                    )
                seen_resolved[resolved] = source_path

            expected_extension = extension_for_language(
                str(entry.get("language") or "")
            )
            actual_extension = Path(source_path).suffix.lower()
            if expected_extension is None:
                result["warnings"].append(
                    "%s: submission %s has an unmapped language"
                    % (manifest_file.name, submission_id)
                )
            elif expected_extension != actual_extension:
                result["extension_mismatches"].append(
                    "%s: submission %s language maps to %s but path is %s"
                    % (
                        manifest_file.name,
                        submission_id,
                        expected_extension,
                        actual_extension,
                    )
                )
                continue

            if not target.is_file():
                result["missing_files"].append(
                    "%s: submission %s is missing %s"
                    % (manifest_file.name, submission_id, source_path)
                )
                continue

            expected = entry.get("source_sha256")
            actual = hashlib.sha256(target.read_bytes()).hexdigest()
            if expected and actual != expected:
                result["hash_mismatches"].append(
                    "%s: submission %s hash mismatch at %s"
                    % (manifest_file.name, submission_id, source_path)
                )
                continue

            result["verified"] += 1

        unresolved = data.get("unresolved", {})
        if isinstance(unresolved, dict):
            platform = str(data.get("platform") or manifest_file.stem)
            for submission_id in unresolved:
                if "%s:%s" % (platform, submission_id) in seen_identities:
                    result["warnings"].append(
                        "%s: submission %s/%s is both archived and unresolved"
                        % (manifest_file.name, platform, submission_id)
                    )

    archive_root = repo_root / "submissions"
    if archive_root.is_dir():
        for current, dirs, files in os.walk(archive_root):
            dirs[:] = [
                name
                for name in dirs
                if name != "__pycache__" and not name.startswith(".")
            ]
            for filename in files:
                if filename.startswith("."):
                    continue
                relative = Path(current, filename).relative_to(repo_root).as_posix()
                if relative not in referenced_paths:
                    result["orphan_files"].append(relative)

    return result


def _iso_now(now: Optional[datetime] = None) -> str:
    moment = now or datetime.now(timezone.utc)
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc).isoformat()
