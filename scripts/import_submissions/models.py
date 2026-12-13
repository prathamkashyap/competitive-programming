"""
Data models for the cloud-only submission importer.

Metadata models never carry source code. Source text lives only on
``SubmissionCandidate``, whose representation is redacted.
"""

from dataclasses import dataclass, field
from typing import Any, Dict, Optional


@dataclass(frozen=True)
class SubmissionMetadata:
    """Normalized metadata for one archived submission (never source code)."""

    platform: str
    account_handle: str
    submission_id: str
    problem_id: str
    language: str
    verdict: str
    source_path: str
    source_sha256: str
    import_method: str
    retrieved_at: str
    problem_title: Optional[str] = None
    submitted_at: Optional[str] = None
    problem_url: Optional[str] = None
    submission_url: Optional[str] = None

    def to_dict(self) -> Dict[str, Any]:
        """Serialize metadata, omitting fields the platform did not provide."""
        data: Dict[str, Any] = {
            "platform": self.platform,
            "account_handle": self.account_handle,
            "submission_id": self.submission_id,
            "problem_id": self.problem_id,
            "language": self.language,
            "verdict": self.verdict,
            "source_path": self.source_path,
            "source_sha256": self.source_sha256,
            "import_method": self.import_method,
            "retrieved_at": self.retrieved_at,
        }
        if self.problem_title is not None:
            data["problem_title"] = self.problem_title
        if self.submitted_at is not None:
            data["submitted_at"] = self.submitted_at
        if self.problem_url is not None:
            data["problem_url"] = self.problem_url
        if self.submission_url is not None:
            data["submission_url"] = self.submission_url
        return data


@dataclass
class SubmissionCandidate:
    """A validated submission held in memory for import."""

    metadata: SubmissionMetadata
    source: str = field(repr=False)
