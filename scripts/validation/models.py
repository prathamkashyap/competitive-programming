"""
Data models for incremental code validation.
"""

from dataclasses import dataclass, field
from pathlib import Path
from typing import Any, Dict, List, Optional


@dataclass(frozen=True)
class FileChange:
    """One entry from a git name-status diff."""

    status: str
    path: str
    old_path: Optional[str] = None

    @property
    def code(self) -> str:
        """Single-letter change code (A, M, D, R, C, T, ...)."""
        return (self.status or "")[:1].upper()


@dataclass(frozen=True)
class ValidationTarget:
    """A source file that may need validation."""

    path: str
    absolute_path: Path
    sha256: str
    platform: str
    language: str
    submission_id: Optional[str] = None


@dataclass
class CompileResult:
    """Result of compiling one file."""

    success: bool
    error: str = ""
    skip_reason: str = ""


@dataclass
class ValidationOutcome:
    """Per-file outcome summary (path and status only)."""

    path: str
    status: str
    detail: str = ""


@dataclass
class ValidationReport:
    """Counters and outcomes for one incremental validation run."""

    mode: str = "incremental"
    validated: int = 0
    revalidated: int = 0
    skipped: int = 0
    failed: int = 0
    unsupported: int = 0
    deleted: int = 0
    ledger_records: int = 0
    ledger_changed: bool = False
    ledger_saved: bool = False
    ledger_migrated: int = 0
    ledger_migration_dropped: int = 0
    profile_escalated: bool = False
    escalated_languages: List[str] = field(default_factory=list)
    language_counts: Dict[str, Dict[str, int]] = field(default_factory=dict)
    unsupported_languages: Dict[str, int] = field(default_factory=dict)
    stale_manifest_references: List[str] = field(default_factory=list)
    unsafe_paths: List[str] = field(default_factory=list)
    outcomes: List[ValidationOutcome] = field(default_factory=list)
    errors: List[str] = field(default_factory=list)

    @property
    def ok(self) -> bool:
        return self.failed == 0 and not self.stale_manifest_references

    def to_dict(self) -> Dict[str, Any]:
        """Serialize counters only; never includes source text."""
        return {
            "mode": self.mode,
            "validated": self.validated,
            "revalidated": self.revalidated,
            "skipped": self.skipped,
            "failed": self.failed,
            "unsupported": self.unsupported,
            "deleted": self.deleted,
            "ledger_records": self.ledger_records,
            "ledger_changed": self.ledger_changed,
            "ledger_saved": self.ledger_saved,
            "ledger_migrated": self.ledger_migrated,
            "ledger_migration_dropped": self.ledger_migration_dropped,
            "profile_escalated": self.profile_escalated,
            "escalated_languages": list(self.escalated_languages),
            "language_counts": {
                language: dict(counts)
                for language, counts in sorted(self.language_counts.items())
            },
            "unsupported_languages": dict(sorted(self.unsupported_languages.items())),
            "stale_manifest_references": list(self.stale_manifest_references),
            "unsafe_paths": list(self.unsafe_paths),
            "outcomes": [
                {"path": item.path, "status": item.status, "detail": item.detail}
                for item in self.outcomes
            ],
            "errors": list(self.errors),
        }

    def summary_lines(self) -> List[str]:
        lines = [
            "Incremental Validation Summary",
            "  Mode: %s" % self.mode,
            "  Validated: %d" % self.validated,
            "  Revalidated: %d" % self.revalidated,
            "  Skipped (already validated): %d" % self.skipped,
            "  Failed: %d" % self.failed,
            "  Unsupported or environment-blocked: %d" % self.unsupported,
            "  Deleted records removed: %d" % self.deleted,
            "  Ledger records: %d" % self.ledger_records,
            "  Ledger changed: %s" % ("yes" if self.ledger_changed else "no"),
            "  Ledger saved: %s" % ("yes" if self.ledger_saved else "no"),
        ]
        if self.ledger_migrated or self.ledger_migration_dropped:
            lines.append(
                "  Ledger migration: %d preserved, %d dropped"
                % (self.ledger_migrated, self.ledger_migration_dropped)
            )
        if self.profile_escalated:
            lines.append(
                "  Validation profile changed: full revalidation performed for %s"
                % ", ".join(self.escalated_languages)
            )
        for language, counts in sorted(self.language_counts.items()):
            lines.append(
                "  [%s] validated=%d revalidated=%d skipped=%d failed=%d unsupported=%d deleted=%d"
                % (
                    language,
                    counts.get("validated", 0),
                    counts.get("revalidated", 0),
                    counts.get("skipped", 0),
                    counts.get("failed", 0),
                    counts.get("unsupported", 0),
                    counts.get("deleted", 0),
                )
            )
        if self.unsupported_languages:
            lines.append(
                "  Unsupported languages: %s"
                % ", ".join(
                    "%s (%d)" % (language, count)
                    for language, count in sorted(self.unsupported_languages.items())
                )
            )
        if self.stale_manifest_references:
            lines.append("  Stale submission manifest references:")
            for reference in self.stale_manifest_references:
                lines.append("    - %s" % reference)
        if self.unsafe_paths:
            lines.append("  Rejected unsafe changed paths: %d" % len(self.unsafe_paths))
            for path in self.unsafe_paths:
                lines.append("    - %s" % path)
        for error in self.errors:
            lines.append("  Error: %s" % error)
        return lines
