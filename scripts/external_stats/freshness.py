"""
Freshness classification for external platform statistics.

Freshness is derived from each platform's own retrieval timestamp, never from
the workflow execution time.

Policy (documented in docs/STATS_METHODOLOGY.md):
- fresh: live data retrieved within 48 hours
- aging: live data older than 48 hours but within 96 hours
- stale: live data older than 96 hours, or a missing/invalid timestamp
- snapshot: any non-live source (screenshot snapshot), regardless of age
- unavailable: no usable metrics, or a failed/unavailable/unconfigured status
"""

from datetime import datetime, timezone
from typing import Any, Optional

FRESH_HOURS = 48
AGING_HOURS = 96

FRESH = "fresh"
AGING = "aging"
STALE = "stale"
SNAPSHOT = "snapshot"
UNAVAILABLE = "unavailable"

_UNAVAILABLE_STATUSES = {"failed", "unavailable", "unconfigured"}


def parse_timestamp(value: Any) -> Optional[datetime]:
    """Parse an ISO timestamp into an aware UTC datetime, or None."""
    if not value:
        return None
    try:
        moment = datetime.fromisoformat(str(value).replace("Z", "+00:00"))
    except ValueError:
        return None
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc)


def _status_value(status: Any) -> str:
    if status is None:
        return ""
    return str(getattr(status, "value", status)).lower()


def classify_freshness(
    retrieved_at: Any,
    source_type: str = "live",
    status: Any = None,
    has_metrics: bool = True,
    now: Optional[datetime] = None,
) -> str:
    """Classify one platform's data freshness."""
    if not has_metrics or _status_value(status) in _UNAVAILABLE_STATUSES:
        return UNAVAILABLE

    if source_type != "live":
        return SNAPSHOT

    moment = parse_timestamp(retrieved_at)
    if moment is None:
        return STALE

    current = now or datetime.now(timezone.utc)
    if current.tzinfo is None:
        current = current.replace(tzinfo=timezone.utc)
    age_hours = (current.astimezone(timezone.utc) - moment).total_seconds() / 3600.0

    if age_hours < 0:
        return STALE
    if age_hours <= FRESH_HOURS:
        return FRESH
    if age_hours <= AGING_HOURS:
        return AGING
    return STALE
