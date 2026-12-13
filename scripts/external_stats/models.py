"""
Data models for external platform statistics.
"""

from dataclasses import dataclass, field
from typing import Optional, Dict, Any
from enum import Enum
from datetime import datetime

from .freshness import classify_freshness


class RetrievalStatus(Enum):
    """Status of external statistics retrieval."""
    SUCCESS = "success"
    PARTIAL = "partial"
    UNAVAILABLE = "unavailable"
    UNCONFIGURED = "unconfigured"
    FAILED = "failed"


@dataclass
class PlatformStats:
    """Statistics for a competitive programming platform."""
    platform: str
    username: str
    profile_url: str
    metrics: Dict[str, Any] = field(default_factory=dict)
    source: str = ""
    source_type: str = "live"  # "live" or "snapshot"
    retrieval_method: str = ""
    retrieved_at: str = ""
    status: RetrievalStatus = RetrievalStatus.UNCONFIGURED
    error: Optional[str] = None

    def freshness(self, now=None) -> str:
        """Freshness derived from this platform's own retrieval timestamp."""
        return classify_freshness(
            retrieved_at=self.retrieved_at,
            source_type=self.source_type,
            status=self.status,
            has_metrics=bool(self.metrics),
            now=now,
        )

    def to_dict(self) -> Dict[str, Any]:
        """Convert to dictionary for JSON serialization."""
        return {
            "platform": self.platform,
            "username": self.username,
            "profile_url": self.profile_url,
            "metrics": self.metrics,
            "source": self.source,
            "source_type": self.source_type,
            "retrieval_method": self.retrieval_method,
            "retrieved_at": self.retrieved_at,
            "status": self.status.value,
            "error": self.error,
        }
