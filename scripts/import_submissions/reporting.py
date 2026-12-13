"""
Import reporting.

Reports contain counters and short error descriptions only. Submission source
text must never be passed into a report.
"""

from dataclasses import dataclass, field
from typing import Any, Dict, List, Optional


@dataclass
class ImportReport:
    """Counters describing one dry run or import."""

    platform: str
    account_handle: str
    dry_run: bool
    mode: str = "full"
    pages_fetched: int = 0
    submissions_seen: int = 0
    accepted: int = 0
    rejected: int = 0
    importable: int = 0
    imported: int = 0
    existing: int = 0
    duplicates: int = 0
    confirmed_duplicates: int = 0
    missing_source: int = 0
    unsupported_language: int = 0
    missing_problem_id: int = 0
    invalid_submission_id: int = 0
    collisions: int = 0
    retrieval_failures: int = 0
    integrity_failures: int = 0
    reached_history_end: bool = False
    checkpoint_before: Optional[int] = None
    checkpoint_after: Optional[int] = None
    unresolved_before: int = 0
    unresolved_due: int = 0
    unresolved_recorded: int = 0
    unresolved_resolved: int = 0
    unresolved_total: int = 0
    rescan_unresolved: bool = False
    periodic_rescan: bool = False
    full_history_completed: bool = False
    timestamp_update_prepared: bool = False
    timestamp_persisted: bool = False
    validation_summary: Optional[Dict[str, Any]] = None
    errors: List[str] = field(default_factory=list)

    def to_dict(self) -> Dict[str, Any]:
        """Serialize the report for a workflow summary or JSON file."""
        return {
            "platform": self.platform,
            "account_handle": self.account_handle,
            "dry_run": self.dry_run,
            "mode": self.mode,
            "pages_fetched": self.pages_fetched,
            "submissions_seen": self.submissions_seen,
            "accepted": self.accepted,
            "rejected": self.rejected,
            "importable": self.importable,
            "imported": self.imported,
            "existing": self.existing,
            "duplicates": self.duplicates,
            "confirmed_duplicates": self.confirmed_duplicates,
            "missing_source": self.missing_source,
            "unsupported_language": self.unsupported_language,
            "missing_problem_id": self.missing_problem_id,
            "invalid_submission_id": self.invalid_submission_id,
            "collisions": self.collisions,
            "retrieval_failures": self.retrieval_failures,
            "integrity_failures": self.integrity_failures,
            "reached_history_end": self.reached_history_end,
            "checkpoint_before": self.checkpoint_before,
            "checkpoint_after": self.checkpoint_after,
            "unresolved_before": self.unresolved_before,
            "unresolved_due": self.unresolved_due,
            "unresolved_recorded": self.unresolved_recorded,
            "unresolved_resolved": self.unresolved_resolved,
            "unresolved_total": self.unresolved_total,
            "rescan_unresolved": self.rescan_unresolved,
            "periodic_rescan": self.periodic_rescan,
            "full_history_completed": self.full_history_completed,
            "timestamp_update_prepared": self.timestamp_update_prepared,
            "timestamp_persisted": self.timestamp_persisted,
            "validation": self.validation_summary,
            "errors": list(self.errors),
        }

    def summary_lines(self) -> List[str]:
        """Human-readable counters; never includes source text."""
        label = "Dry run" if self.dry_run else "Import"
        lines = [
            "%s summary for %s (@%s)" % (label, self.platform, self.account_handle),
            "  Mode: %s" % self.mode,
            "  Pages fetched: %d" % self.pages_fetched,
            "  Submissions seen: %d" % self.submissions_seen,
            "  Accepted (OK): %d" % self.accepted,
            "  Rejected attempts: %d" % self.rejected,
            "  Importable source files: %d" % self.importable,
            "  Imported source files: %d" % self.imported,
            "  Already archived: %d" % self.existing,
            "  Confirmed identical duplicates: %d" % self.confirmed_duplicates,
            "  Duplicate IDs in response: %d" % self.duplicates,
            "  Unresolved before/due/recorded/resolved/total: %d/%d/%d/%d/%d"
            % (
                self.unresolved_before,
                self.unresolved_due,
                self.unresolved_recorded,
                self.unresolved_resolved,
                self.unresolved_total,
            ),
            "  Full rescan for unresolved: %s"
            % ("yes" if self.rescan_unresolved else "no"),
            "  Periodic full-history rescan requested: %s"
            % ("yes" if self.periodic_rescan else "no"),
            "  Full-history traversal completed: %s"
            % ("yes" if self.full_history_completed else "no"),
            "  Completion timestamp prepared: %s"
            % ("yes" if self.timestamp_update_prepared else "no"),
            "  Completion timestamp persisted: %s"
            % ("yes" if self.timestamp_persisted else "no"),
            "  Missing source: %d" % self.missing_source,
            "  Unsupported language: %d" % self.unsupported_language,
            "  Missing problem ID: %d" % self.missing_problem_id,
            "  Invalid submission ID: %d" % self.invalid_submission_id,
            "  Path collisions: %d" % self.collisions,
            "  Retrieval failures: %d" % self.retrieval_failures,
            "  Integrity failures: %d" % self.integrity_failures,
            "  History fully scanned: %s" % ("yes" if self.reached_history_end else "no"),
            "  Checkpoint: %s -> %s" % (self.checkpoint_before, self.checkpoint_after),
        ]
        if self.validation_summary:
            lines.append(
                "  Source validation: %d validated, %d skipped, %d failed, %d unsupported"
                % (
                    self.validation_summary.get("validated", 0),
                    self.validation_summary.get("skipped", 0),
                    self.validation_summary.get("failed", 0),
                    self.validation_summary.get("unsupported", 0),
                )
            )
            unsupported = self.validation_summary.get("unsupported_languages") or {}
            if unsupported:
                lines.append(
                    "  Unsupported languages: %s"
                    % ", ".join(
                        "%s (%d)" % (language, count)
                        for language, count in sorted(unsupported.items())
                    )
                )
        for error in self.errors:
            lines.append("  Error: %s" % error)
        return lines
