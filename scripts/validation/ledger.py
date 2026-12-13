"""
Persistent validation ledger.

Schema version 2 is multi-language. Records are keyed by normalized
repository-relative path and describe an exact validated version. Schema
version 1 (C++ only) is migrated on load: successful records with a content
hash and profile are preserved, everything else is dropped.

The ledger is deterministic JSON stored in the repository. Source code is
never stored.
"""

import hashlib
import json
import os
import re
import stat
import tempfile
from pathlib import Path, PurePosixPath
from typing import Any, Dict, Iterable, List, Optional, Sequence, Tuple

from .discovery import IGNORE_DIRS, derive_target_metadata, language_for_extension
from .models import ValidationTarget


LEDGER_SCHEMA_VERSION = 2
MIGRATABLE_SCHEMA_VERSIONS = (1,)
DEFAULT_LEDGER_RELATIVE_PATH = "data/validation/ledger.json"
LEGACY_CPP_LEDGER_RELATIVE_PATH = "data/validation/cpp-ledger.json"

_FORBIDDEN_KEYS = {"source", "source_code", "code", "content"}
_REUSABLE_RESULT = "passed"
_SHA256_PATTERN = re.compile(r"^[0-9a-f]{64}$")


class LedgerError(Exception):
    """Raised when a ledger is malformed or cannot be written safely."""


def _check_common(ledger_path: Path, key: str, record: Any) -> None:
    if not isinstance(key, str) or not key:
        raise LedgerError("Validation ledger %s contains an empty record key" % ledger_path)
    if not isinstance(record, dict):
        raise LedgerError("Validation ledger %s contains an invalid record" % ledger_path)
    forbidden = _FORBIDDEN_KEYS.intersection(record)
    if forbidden:
        raise LedgerError(
            "Validation ledger %s contains forbidden source fields: %s"
            % (ledger_path, ", ".join(sorted(forbidden)))
        )
    stored_path = record.get("path")
    if stored_path is not None and stored_path != key:
        raise LedgerError(
            "Validation ledger %s has a record whose path does not match its key"
            % ledger_path
        )


def _validate_v2_records(
    records: Dict[str, Any], ledger_path: Path
) -> Dict[str, Dict[str, Any]]:
    clean: Dict[str, Dict[str, Any]] = {}
    for key, record in records.items():
        _check_common(ledger_path, key, record)
        normalized = dict(record)
        language = normalized.get("language")
        if not isinstance(language, str) or not language.strip():
            normalized["language"] = (
                language_for_extension(PurePosixPath(key).suffix) or "unknown"
            )
        clean[key] = normalized
    return clean


def _migrate_v1_records(
    records: Dict[str, Any], ledger_path: Path
) -> Tuple[Dict[str, Dict[str, Any]], int]:
    clean: Dict[str, Dict[str, Any]] = {}
    dropped = 0
    for key, record in records.items():
        if not isinstance(record, dict):
            dropped += 1
            continue
        _check_common(ledger_path, key, record)

        if (
            record.get("result") != _REUSABLE_RESULT
            or not _SHA256_PATTERN.match(str(record.get("sha256") or ""))
            or not str(record.get("validation_profile") or "")
        ):
            dropped += 1
            continue

        migrated = dict(record)
        migrated["language"] = str(migrated.get("language") or "cpp")
        if not migrated.get("platform"):
            migrated["platform"] = derive_target_metadata(key)["platform"]
        clean[key] = migrated

    return clean, dropped


def load_ledger(
    path: Path,
    legacy_cpp_path: Optional[Path] = None,
) -> "ValidationLedger":
    """
    Load the configured ledger, falling back to the legacy C++ ledger.

    A missing ledger yields an empty ledger. A legacy ledger is marked so that
    the migrated document replaces it on the next successful save.
    """
    path = Path(path)
    if path.exists():
        return ValidationLedger.load(path)

    if legacy_cpp_path is not None:
        legacy = Path(legacy_cpp_path)
        if legacy.exists():
            ledger = ValidationLedger.load(legacy)
            ledger.legacy_source = legacy
            return ledger

    return ValidationLedger()


class ValidationLedger:
    """In-memory representation of the durable validation ledger."""

    def __init__(
        self,
        records: Optional[Dict[str, Dict[str, Any]]] = None,
        schema_version: int = LEDGER_SCHEMA_VERSION,
        existed: bool = False,
        migrated_records: int = 0,
        dropped_records: int = 0,
        migration_pending: bool = False,
        legacy_source: Optional[Path] = None,
    ) -> None:
        self.records: Dict[str, Dict[str, Any]] = dict(records or {})
        self.schema_version = schema_version
        self.existed = existed
        self.migrated_records = migrated_records
        self.dropped_records = dropped_records
        self.migration_pending = migration_pending
        self.legacy_source = legacy_source
        self._original = json.loads(json.dumps(self.records))

    def __len__(self) -> int:
        return len(self.records)

    def get(self, path: str) -> Optional[Dict[str, Any]]:
        return self.records.get(path)

    def put(self, record: Dict[str, Any]) -> None:
        path = str(record.get("path") or "")
        if not path:
            raise LedgerError("Cannot store a ledger record without a path")
        self.records[path] = record

    def remove(self, path: str) -> bool:
        return self.records.pop(path, None) is not None

    @property
    def changed(self) -> bool:
        return self.migration_pending or self.records != self._original

    def profile_fingerprints(self, language: Optional[str] = None) -> Iterable[str]:
        for record in self.records.values():
            if language is not None and (record.get("language") or "cpp") != language:
                continue
            value = record.get("validation_profile")
            if value:
                yield str(value)

    @classmethod
    def load(cls, path: Path, missing_ok: bool = True) -> "ValidationLedger":
        """Load a ledger. Missing files yield an empty ledger when allowed."""
        path = Path(path)
        if not path.exists():
            if missing_ok:
                return cls(existed=False)
            raise LedgerError("Validation ledger is missing: %s" % path)

        try:
            with open(path, "r", encoding="utf-8") as handle:
                data = json.load(handle)
        except (OSError, ValueError) as error:
            raise LedgerError(
                "Validation ledger is invalid or unreadable: %s (%s)"
                % (path, type(error).__name__)
            ) from None

        if not isinstance(data, dict):
            raise LedgerError("Validation ledger %s is not a JSON object" % path)

        schema_version = data.get("schema_version")
        records = data.get("records")
        if not isinstance(records, dict):
            raise LedgerError("Validation ledger %s has an invalid records object" % path)

        if schema_version == LEDGER_SCHEMA_VERSION:
            return cls(
                records=_validate_v2_records(records, path),
                schema_version=schema_version,
                existed=True,
            )

        if schema_version in MIGRATABLE_SCHEMA_VERSIONS:
            migrated, dropped = _migrate_v1_records(records, path)
            return cls(
                records=migrated,
                schema_version=LEDGER_SCHEMA_VERSION,
                existed=True,
                migrated_records=len(migrated),
                dropped_records=dropped,
                migration_pending=True,
            )

        raise LedgerError(
            "Validation ledger %s has unsupported schema version %r"
            % (path, schema_version)
        )

    def to_dict(self) -> Dict[str, Any]:
        return {
            "schema_version": self.schema_version,
            "records": {key: self.records[key] for key in sorted(self.records)},
        }

    def save(self, path: Path) -> None:
        """Atomically persist the ledger with deterministic formatting."""
        path = Path(path)
        for record in self.records.values():
            forbidden = _FORBIDDEN_KEYS.intersection(record)
            if forbidden:
                raise LedgerError(
                    "Refusing to write source fields into the validation ledger: %s"
                    % ", ".join(sorted(forbidden))
                )

        payload = json.dumps(self.to_dict(), indent=2, sort_keys=True) + "\n"
        path.parent.mkdir(parents=True, exist_ok=True)
        fd, temporary = tempfile.mkstemp(prefix=".ledger-", suffix=".json", dir=str(path.parent))
        try:
            with os.fdopen(fd, "w", encoding="utf-8") as handle:
                handle.write(payload)
                handle.flush()
                os.fsync(handle.fileno())
            os.replace(temporary, path)
        except Exception:
            try:
                os.unlink(temporary)
            except OSError:
                pass
            raise

        self.schema_version = LEDGER_SCHEMA_VERSION
        self.migration_pending = False
        self._original = json.loads(json.dumps(self.records))

        if self.legacy_source is not None and self.legacy_source != path:
            try:
                self.legacy_source.unlink()
            except OSError:
                pass
            self.legacy_source = None

    def prune_missing(
        self,
        repo_root: Path,
        roots: Optional[Sequence[str]] = None,
    ) -> List[str]:
        """
        Remove records whose files no longer exist inside the scanned scope.

        A normal repository scan does not touch records outside it (for example
        submission records under ``submissions/``).
        """
        repo_root = Path(repo_root)
        removed: List[str] = []
        for path in sorted(self.records):
            if not _path_in_scope(path, roots):
                continue
            if not (repo_root / path).exists():
                self.records.pop(path, None)
                removed.append(path)
        return removed


def _path_in_scope(record_path: str, roots: Optional[Sequence[str]]) -> bool:
    if roots:
        for root in roots:
            normalized = root.strip("/")
            if record_path == normalized or record_path.startswith(normalized + "/"):
                return True
        return False
    parts = PurePosixPath(record_path).parts[:-1]
    return not any(part in IGNORE_DIRS for part in parts)


def record_is_reusable(
    record: Optional[Dict[str, Any]],
    target: ValidationTarget,
    profile_fingerprint: str,
) -> bool:
    """Only a successful record matching identity, content, and profile is reusable."""
    if not record:
        return False
    return (
        record.get("result") == _REUSABLE_RESULT
        and record.get("sha256") == target.sha256
        and record.get("validation_profile") == profile_fingerprint
        and record.get("platform") == target.platform
        and record.get("language") == target.language
        and (record.get("submission_id") or None) == (target.submission_id or None)
    )


def make_record(
    target: ValidationTarget,
    profile_fingerprint: str,
    toolchain: Dict[str, Any],
    validator_version: str,
    validated_at: str,
) -> Dict[str, Any]:
    """Build a metadata-only ledger record for a successful validation."""
    return {
        "path": target.path,
        "sha256": target.sha256,
        "platform": target.platform,
        "language": target.language,
        "submission_id": target.submission_id,
        "validation_profile": profile_fingerprint,
        "toolchain": {
            "compiler": toolchain.get("compiler"),
            "version": toolchain.get("version"),
            "standard": toolchain.get("standard"),
            "flags": list(toolchain.get("flags") or []),
        },
        "result": _REUSABLE_RESULT,
        "validator_version": validator_version,
        "validated_at": validated_at,
    }


def _record_rank(record: Dict[str, Any]) -> Tuple[str, str, str]:
    return (
        str(record.get("validated_at") or ""),
        str(record.get("sha256") or ""),
        str(record.get("validation_profile") or ""),
    )


def normalize_ledger_document(
    document: Dict[str, Any], label: str = "<merge>"
) -> Dict[str, Dict[str, Any]]:
    """Normalize a v1 or v2 ledger document to a v2 record mapping."""
    if not isinstance(document, dict):
        raise LedgerError("Ledger document %s is not an object" % label)
    schema = document.get("schema_version")
    records = document.get("records")
    if not isinstance(records, dict):
        raise LedgerError("Ledger document %s has no records object" % label)
    if schema == LEDGER_SCHEMA_VERSION:
        return _validate_v2_records(records, Path(label))
    if schema in MIGRATABLE_SCHEMA_VERSIONS:
        migrated, _ = _migrate_v1_records(records, Path(label))
        return migrated
    raise LedgerError("Unsupported ledger schema in %s: %r" % (label, schema))


def merge_ledger_documents_3way(
    base: Dict[str, Any],
    ours: Dict[str, Any],
    theirs: Dict[str, Any],
) -> Dict[str, Any]:
    """
    Three-way merge of ledger documents.

    A record deleted on either side stays deleted, even when the other side
    modified it. Independent additions on both sides are preserved, and two
    different modifications of the same path keep the greatest
    (validated_at, sha256, profile) tuple. This cannot resurrect a deleted
    record the way a plain union can.
    """
    base_records = normalize_ledger_document(base, "<base>")
    ours_records = normalize_ledger_document(ours, "<ours>")
    theirs_records = normalize_ledger_document(theirs, "<theirs>")

    merged: Dict[str, Dict[str, Any]] = {}
    for path in sorted(set(base_records) | set(ours_records) | set(theirs_records)):
        base_record = base_records.get(path)
        ours_record = ours_records.get(path)
        theirs_record = theirs_records.get(path)

        if ours_record == theirs_record:
            chosen = ours_record
        elif base_record is not None:
            if ours_record is None or theirs_record is None:
                chosen = None
            elif ours_record == base_record:
                chosen = theirs_record
            elif theirs_record == base_record:
                chosen = ours_record
            else:
                chosen = max((ours_record, theirs_record), key=_record_rank)
        else:
            if ours_record is None:
                chosen = theirs_record
            elif theirs_record is None:
                chosen = ours_record
            else:
                chosen = max((ours_record, theirs_record), key=_record_rank)

        if chosen is not None:
            merged[path] = chosen

    return {"schema_version": LEDGER_SCHEMA_VERSION, "records": merged}


def _record_matches_tree(
    path: str,
    record: Dict[str, Any],
    repo_root: Path,
    verify_content: bool,
) -> bool:
    pure = PurePosixPath(path)
    if (
        not path
        or pure.is_absolute()
        or ".." in pure.parts
        or "\\" in path
        or "\x00" in path
    ):
        return False

    candidate = repo_root.joinpath(*pure.parts)
    try:
        if candidate.is_symlink():
            return False
        resolved = candidate.resolve(strict=True)
        resolved.relative_to(repo_root)
        if not stat.S_ISREG(resolved.stat().st_mode):
            return False

        if verify_content:
            expected = record.get("sha256")
            if not expected:
                return False
            actual = hashlib.sha256(resolved.read_bytes()).hexdigest()
            if actual != expected:
                return False

        metadata = derive_target_metadata(path)
        if record.get("platform") and record["platform"] != metadata["platform"]:
            return False
        if record.get("language") and record["language"] != metadata["language"]:
            return False
        if (record.get("submission_id") or None) != (metadata["submission_id"] or None):
            return False
    except (OSError, RuntimeError, UnicodeError, ValueError):
        return False

    return True


def reconcile_ledger_records(
    records: Dict[str, Dict[str, Any]],
    repo_root: Path,
    roots: Optional[Sequence[str]] = None,
    verify_content: bool = True,
) -> Tuple[Dict[str, Dict[str, Any]], List[str]]:
    """
    Drop records that no longer match the checked-out source tree.

    A record is preserved only when its path is a regular file inside the
    repository, its content hash matches, and its path-derived identity matches.
    Records outside ``roots`` (when given) are preserved untouched, matching the
    scope-aware pruning behavior.
    """
    repo_root = Path(repo_root).resolve()
    kept: Dict[str, Dict[str, Any]] = {}
    removed: List[str] = []

    for path, record in sorted(records.items()):
        if roots and not _path_in_scope(path, roots):
            kept[path] = record
            continue
        if _record_matches_tree(path, record, repo_root, verify_content):
            kept[path] = record
        else:
            removed.append(path)

    return kept, removed


def merge_ledger_documents(
    ours: Dict[str, Any],
    theirs: Dict[str, Any],
) -> Dict[str, Any]:
    """
    Merge two ledger documents deterministically.

    Used to resolve a concurrent-update conflict during a workflow rebase.
    Records present on one side are kept; records for the same path keep the
    greatest (validated_at, sha256, profile) tuple.
    """
    merged: Dict[str, Dict[str, Any]] = {}
    migrated = 0
    dropped = 0

    for document in (ours, theirs):
        if not isinstance(document, dict):
            raise LedgerError("Ledger document to merge is not an object")
        schema = document.get("schema_version")
        records = document.get("records")
        if not isinstance(records, dict):
            raise LedgerError("Ledger document to merge has no records object")

        if schema == LEDGER_SCHEMA_VERSION:
            normalized = _validate_v2_records(records, Path("<merge>"))
            migrated += len(normalized)
        elif schema in MIGRATABLE_SCHEMA_VERSIONS:
            normalized, dropped_here = _migrate_v1_records(records, Path("<merge>"))
            migrated += len(normalized)
            dropped += dropped_here
        else:
            raise LedgerError("Unsupported ledger schema in merge: %r" % (schema,))

        for path, record in normalized.items():
            existing = merged.get(path)
            if existing is None or _record_rank(record) > _record_rank(existing):
                merged[path] = record

    return {
        "schema_version": LEDGER_SCHEMA_VERSION,
        "records": {key: merged[key] for key in sorted(merged)},
    }


def find_stale_manifest_references(manifest_dir: Path, repo_root: Path) -> List[str]:
    """
    Report submission manifest entries whose archived source file is missing.

    Returns path and submission identifiers only, never source text.
    """
    manifest_dir = Path(manifest_dir)
    if not manifest_dir.is_dir():
        return []

    stale: List[str] = []
    for manifest_file in sorted(manifest_dir.glob("*.json")):
        try:
            with open(manifest_file, "r", encoding="utf-8") as handle:
                data = json.load(handle)
        except (OSError, ValueError):
            stale.append("%s: manifest is unreadable" % manifest_file.name)
            continue
        if not isinstance(data, dict):
            stale.append("%s: manifest is not an object" % manifest_file.name)
            continue
        for entry in data.get("submissions", []):
            if not isinstance(entry, dict):
                continue
            source_path = entry.get("source_path")
            if not source_path:
                continue
            if not (repo_root / source_path).exists():
                stale.append(
                    "%s: submission %s references missing %s"
                    % (
                        manifest_file.name,
                        entry.get("submission_id", "unknown"),
                        source_path,
                    )
                )
    return stale
