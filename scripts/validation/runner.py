"""
Incremental, multi-language validation orchestration.
"""

import hashlib
import stat
from datetime import datetime, timezone
from pathlib import Path, PurePosixPath
from typing import Any, Callable, Dict, List, Mapping, Optional, Sequence

from .discovery import (
    IGNORE_DIRS,
    derive_target_metadata,
    is_source_file,
    iter_source_files,
    normalize_relative,
)
from .ledger import (
    ValidationLedger,
    find_stale_manifest_references,
    load_ledger,
    make_record,
    record_is_reusable,
)
from .models import (
    CompileResult,
    FileChange,
    ValidationOutcome,
    ValidationReport,
    ValidationTarget,
)
from .profile import VALIDATOR_VERSION
from .validators import ValidatorContext


CompileFunction = Callable[[Path, str, List[str]], CompileResult]


def _iso_now(now: Optional[datetime] = None) -> str:
    moment = now or datetime.now(timezone.utc)
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc).isoformat()


def _sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _safe_path_label(path: str, limit: int = 200) -> str:
    text = "".join(char if char.isprintable() else "?" for char in str(path))
    return text[:limit]


def _resolve_changed_path(repo_root: Path, path: str) -> Optional[Path]:
    """
    Resolve a changed path safely inside the repository.

    Rejects absolute paths, parent traversal, NUL bytes, backslash separators,
    symlinked source files, escaping symlinked parents, and non-regular files.
    """
    if not path or "\x00" in path or "\\" in path:
        return None

    pure = PurePosixPath(path)
    if pure.is_absolute() or ".." in pure.parts:
        return None

    resolved_root = Path(repo_root).resolve()
    candidate = Path(repo_root).joinpath(*pure.parts)
    try:
        if candidate.is_symlink():
            return None
        resolved = candidate.resolve(strict=True)
        resolved.relative_to(resolved_root)
        if not stat.S_ISREG(resolved.stat().st_mode):
            return None
    except (OSError, RuntimeError, UnicodeError, ValueError):
        return None

    return candidate


def _changed_path_is_eligible(
    path: str, allowed_extensions: Optional[set] = None
) -> bool:
    suffix = Path(path).suffix.lower()
    if allowed_extensions is not None:
        if suffix not in allowed_extensions:
            return False
    elif not is_source_file(Path(path)):
        return False
    parts = Path(path).parts[:-1]
    if parts and parts[0] == "submissions":
        return True
    return not any(part in IGNORE_DIRS for part in parts)


def _count(report: ValidationReport, language: str, status: str) -> None:
    bucket = report.language_counts.setdefault(
        language,
        {
            "validated": 0,
            "revalidated": 0,
            "skipped": 0,
            "failed": 0,
            "unsupported": 0,
            "deleted": 0,
        },
    )
    bucket[status] = bucket.get(status, 0) + 1


def run_validation(
    repo_root: Path,
    ledger_path: Path,
    profile: Optional[Dict[str, Any]] = None,
    toolchain: Optional[Dict[str, Any]] = None,
    compiler: Optional[str] = None,
    flags: Optional[List[str]] = None,
    compile_fn: Optional[CompileFunction] = None,
    changes: Optional[Sequence[FileChange]] = None,
    scan_roots: Optional[Sequence[str]] = None,
    force: bool = False,
    now: Optional[datetime] = None,
    validator_version: str = VALIDATOR_VERSION,
    manifest_dir: Optional[Path] = None,
    validators: Optional[Mapping[str, ValidatorContext]] = None,
    legacy_ledger_path: Optional[Path] = None,
    extensions: Optional[Sequence[str]] = None,
) -> ValidationReport:
    """
    Validate source files without a reusable successful ledger record.

    ``validators`` maps a language to its context. The legacy single-language
    arguments (``profile``, ``toolchain``, ``compile_fn``) remain supported and
    describe a C++ validator. ``changes`` is a git name-status change list;
    when omitted, the scanned population is hashed and checked against the
    ledger. A changed profile escalates only the affected languages.
    """
    repo_root = Path(repo_root)
    ledger_path = Path(ledger_path)

    if validators is None:
        if profile is None or toolchain is None or compile_fn is None:
            raise ValueError(
                "profile, toolchain and compile_fn are required when validators "
                "is not provided"
            )
        compiler_name = compiler or "c++"
        compile_flags = list(flags or [])
        validators = {
            "cpp": ValidatorContext(
                language="cpp",
                profile=profile,
                toolchain=toolchain,
                validator_version=validator_version,
                validate_fn=lambda path: compile_fn(path, compiler_name, compile_flags),
            )
        }
    contexts: Dict[str, ValidatorContext] = dict(validators)
    fingerprints = {
        language: context.fingerprint
        for language, context in contexts.items()
        if context.available and context.profile
    }

    ledger = load_ledger(ledger_path, legacy_cpp_path=legacy_ledger_path)
    validated_at = _iso_now(now)

    report = ValidationReport(
        mode="forced" if force else ("changed" if changes is not None else "full"),
        ledger_migrated=ledger.migrated_records,
        ledger_migration_dropped=ledger.dropped_records,
    )

    if not ledger.existed:
        report.errors.append(
            "Validation ledger not found at %s; starting from an empty ledger"
            % ledger_path
        )

    change_list = list(changes) if changes is not None else None

    renamed_targets = set()
    if change_list is not None:
        for change in change_list:
            if change.code == "R" and change.old_path and ledger.get(change.old_path):
                renamed_targets.add(change.path)

        deleted = set()
        for change in change_list:
            if change.code == "D":
                deleted.add(change.path)
            elif change.code == "R" and change.old_path:
                deleted.add(change.old_path)

        for path in sorted(deleted):
            record = ledger.get(path)
            if ledger.remove(path):
                language = str((record or {}).get("language") or "cpp")
                report.deleted += 1
                _count(report, language, "deleted")
                report.outcomes.append(
                    ValidationOutcome(path=path, status="deleted")
                )

    escalated = set()
    if change_list is not None and not force and len(ledger) > 0:
        for language, fingerprint in fingerprints.items():
            language_records = [
                record
                for record in ledger.records.values()
                if (record.get("language") or "cpp") == language
            ]
            if not any(
                record.get("validation_profile") == fingerprint
                for record in language_records
            ):
                escalated.add(language)

    if escalated:
        report.profile_escalated = True
        report.escalated_languages = sorted(escalated)
        available_languages = {
            language for language, context in contexts.items() if context.available
        }
        if available_languages and escalated >= available_languages:
            report.mode = "full"

    allowed_extensions = (
        {str(extension).lower() for extension in extensions}
        if extensions
        else None
    )

    candidates: Dict[str, Path] = {}
    if change_list is None:
        for path in iter_source_files(
            repo_root, roots=scan_roots, extensions=extensions
        ):
            candidates[normalize_relative(path, repo_root)] = path
    else:
        for change in change_list:
            if change.code not in ("A", "M", "T", "R", "C"):
                continue
            path = change.path
            if not _changed_path_is_eligible(path, allowed_extensions):
                continue
            candidate = _resolve_changed_path(repo_root, path)
            if candidate is None:
                report.unsafe_paths.append(_safe_path_label(path))
                continue
            candidates.setdefault(path, candidate)

        if escalated:
            for path in iter_source_files(
                repo_root, roots=scan_roots, extensions=extensions
            ):
                relative = normalize_relative(path, repo_root)
                language = derive_target_metadata(relative)["language"]
                if language in escalated:
                    candidates.setdefault(relative, path)

    for relative in sorted(candidates):
        filepath = candidates[relative]
        try:
            content = filepath.read_bytes()
        except OSError:
            report.failed += 1
            _count(report, "unknown", "failed")
            report.outcomes.append(
                ValidationOutcome(path=relative, status="failed", detail="unreadable source")
            )
            continue

        metadata = derive_target_metadata(relative)
        language = str(metadata["language"])
        target = ValidationTarget(
            path=relative,
            absolute_path=filepath,
            sha256=_sha256(content),
            platform=str(metadata["platform"]),
            language=language,
            submission_id=metadata["submission_id"],
        )

        context = contexts.get(language)
        if context is None or not context.available or context.validate_fn is None:
            reason = (
                context.unavailable_reason
                if context is not None
                else "No validator implemented for %s" % language
            )
            report.unsupported += 1
            report.unsupported_languages[language] = (
                report.unsupported_languages.get(language, 0) + 1
            )
            _count(report, language, "unsupported")
            report.outcomes.append(
                ValidationOutcome(path=relative, status="unsupported", detail=reason)
            )
            continue

        fingerprint = fingerprints[context.language]
        record = ledger.get(relative)
        if not force and record_is_reusable(record, target, fingerprint):
            report.skipped += 1
            _count(report, language, "skipped")
            report.outcomes.append(
                ValidationOutcome(path=relative, status="skipped")
            )
            continue

        had_prior_identity = record is not None or relative in renamed_targets
        result = context.validate_fn(filepath)

        if result.success:
            ledger.put(
                make_record(
                    target=target,
                    profile_fingerprint=fingerprint,
                    toolchain=context.toolchain,
                    validator_version=context.validator_version,
                    validated_at=validated_at,
                )
            )
            report.validated += 1
            _count(report, language, "validated")
            if had_prior_identity:
                report.revalidated += 1
                _count(report, language, "revalidated")
            report.outcomes.append(
                ValidationOutcome(path=relative, status="validated")
            )
        elif result.skip_reason:
            report.unsupported += 1
            report.unsupported_languages[language] = (
                report.unsupported_languages.get(language, 0) + 1
            )
            _count(report, language, "unsupported")
            report.outcomes.append(
                ValidationOutcome(
                    path=relative,
                    status="unsupported",
                    detail=result.skip_reason,
                )
            )
        else:
            report.failed += 1
            _count(report, language, "failed")
            report.outcomes.append(
                ValidationOutcome(path=relative, status="failed", detail="validation failed")
            )
            if record is not None and record_is_reusable(record, target, fingerprint):
                ledger.remove(relative)

    if change_list is None:
        removed = ledger.prune_missing(repo_root, roots=scan_roots)
        if removed:
            report.deleted += len(removed)
            for path in removed:
                report.outcomes.append(
                    ValidationOutcome(path=path, status="deleted")
                )

    if manifest_dir is not None:
        report.stale_manifest_references = find_stale_manifest_references(
            Path(manifest_dir), repo_root
        )

    report.ledger_records = len(ledger)
    report.ledger_changed = ledger.changed
    if report.failed == 0 and ledger.changed:
        ledger.save(ledger_path)
        report.ledger_saved = True

    return report
