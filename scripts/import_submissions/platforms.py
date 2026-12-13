"""
Platform capability registry for submission source import.

A platform is marked as source-import capable only when there is a documented,
permitted way to retrieve the account owner's submitted source code. Profile
statistics availability is not evidence of source-export capability.
"""

from dataclasses import dataclass
from enum import Enum
from typing import Dict, List, Tuple


class CapabilityStatus(Enum):
    """Current state of a platform's source-code import capability."""

    IMPLEMENTED = "implemented"
    BLOCKED_PENDING_VERIFICATION = "blocked_pending_verification"
    MANUAL_EXPORT_REQUIRED = "manual_export_required"
    POLICY_REVIEW_REQUIRED = "policy_review_required"
    CONFIGURATION_REQUIRED = "configuration_required"
    NOT_IMPLEMENTED = "not_implemented"

    @property
    def report_label(self) -> str:
        """Short label used in reports."""
        return {
            CapabilityStatus.IMPLEMENTED: "implemented",
            CapabilityStatus.BLOCKED_PENDING_VERIFICATION: "blocked pending verification",
            CapabilityStatus.MANUAL_EXPORT_REQUIRED: "manual export required",
            CapabilityStatus.POLICY_REVIEW_REQUIRED: "blocked pending policy review",
            CapabilityStatus.CONFIGURATION_REQUIRED: "blocked pending configuration",
            CapabilityStatus.NOT_IMPLEMENTED: "not implemented",
        }[self]


@dataclass(frozen=True)
class PlatformCapability:
    """Source-import capability for one platform."""

    platform: str
    status: CapabilityStatus
    notes: str
    prerequisites: Tuple[str, ...] = ()

    @property
    def implemented(self) -> bool:
        return self.status is CapabilityStatus.IMPLEMENTED

    @property
    def report_label(self) -> str:
        return self.status.report_label

    def to_dict(self) -> Dict[str, object]:
        return {
            "platform": self.platform,
            "status": self.status.value,
            "report_label": self.report_label,
            "implemented": self.implemented,
            "notes": self.notes,
            "prerequisites": list(self.prerequisites),
        }


_PLATFORMS: Dict[str, PlatformCapability] = {
    "codeforces": PlatformCapability(
        platform="codeforces",
        status=CapabilityStatus.IMPLEMENTED,
        notes=(
            "Official API user.status with includeSources=true, authenticated "
            "with a Codeforces API key for the account owner."
        ),
        prerequisites=("CODEFORCES_API_KEY", "CODEFORCES_API_SECRET"),
    ),
    "leetcode": PlatformCapability(
        platform="leetcode",
        status=CapabilityStatus.BLOCKED_PENDING_VERIFICATION,
        notes=(
            "Profile statistics use a public GraphQL endpoint. Source export "
            "must be verified against a permitted, documented mechanism first."
        ),
    ),
    "codechef": PlatformCapability(
        platform="codechef",
        status=CapabilityStatus.BLOCKED_PENDING_VERIFICATION,
        notes=(
            "Profile statistics use embedded page state. Source export must be "
            "verified against a permitted, documented mechanism first."
        ),
    ),
    "hackerrank": PlatformCapability(
        platform="hackerrank",
        status=CapabilityStatus.BLOCKED_PENDING_VERIFICATION,
        notes=(
            "Profile statistics use public REST endpoints. Personal practice "
            "source export must be verified before a connector is added."
        ),
    ),
    "hackerearth": PlatformCapability(
        platform="hackerearth",
        status=CapabilityStatus.BLOCKED_PENDING_VERIFICATION,
        notes=(
            "Profile statistics use a public API. Source export must be "
            "verified against a permitted, documented mechanism first."
        ),
    ),
    "geeksforgeeks": PlatformCapability(
        platform="geeksforgeeks",
        status=CapabilityStatus.BLOCKED_PENDING_VERIFICATION,
        notes=(
            "Profile statistics use embedded state and a practice API. Source "
            "export must be verified against a permitted mechanism first."
        ),
    ),
    "atcoder": PlatformCapability(
        platform="atcoder",
        status=CapabilityStatus.POLICY_REVIEW_REQUIRED,
        notes=(
            "Requires policy and account-setting review, including AtCoder's "
            "submitted-code licensing policy and AI-training preferences."
        ),
        prerequisites=("AtCoder account privacy and submission-code settings review",),
    ),
    "cses": PlatformCapability(
        platform="cses",
        status=CapabilityStatus.CONFIGURATION_REQUIRED,
        notes=(
            "Requires account-specific configuration and access assessment. "
            "Only the generic problemset URL is known; no account identifier "
            "is assumed."
        ),
        prerequisites=("CSES account configuration review",),
    ),
}

PLATFORM_ORDER: Tuple[str, ...] = (
    "leetcode",
    "codeforces",
    "codechef",
    "hackerrank",
    "hackerearth",
    "geeksforgeeks",
    "atcoder",
    "cses",
)


def get_capability(platform: str) -> PlatformCapability:
    """Return the capability entry for a platform."""
    key = (platform or "").strip().lower()
    if key in _PLATFORMS:
        return _PLATFORMS[key]
    return PlatformCapability(
        platform=key or "unknown",
        status=CapabilityStatus.NOT_IMPLEMENTED,
        notes="No connector or verified source-export method is registered.",
    )


def all_capabilities() -> List[PlatformCapability]:
    """Return all registered capabilities in canonical order."""
    return [_PLATFORMS[name] for name in PLATFORM_ORDER]


def capability_rows() -> List[Dict[str, object]]:
    """Return capability entries as plain dictionaries."""
    return [capability.to_dict() for capability in all_capabilities()]


def source_import_status(platform: str) -> str:
    """Return the report label for a platform's source import state."""
    return get_capability(platform).report_label


def is_source_import_supported(platform: str) -> bool:
    """True only for platforms with an implemented source connector."""
    return get_capability(platform).implemented


def require_source_import_supported(platform: str) -> PlatformCapability:
    """Return the capability or raise a clear error when unsupported."""
    capability = get_capability(platform)
    if not capability.implemented:
        raise ValueError(
            "Source import for %s is %s" % (capability.platform, capability.report_label)
        )
    return capability


def render_capability_table() -> List[str]:
    """Render the registry as Markdown table lines."""
    lines = [
        "| Platform | Source Import | Notes |",
        "| :--- | :--- | :--- |",
    ]
    for capability in all_capabilities():
        lines.append(
            "| %s | `%s` | %s |"
            % (capability.platform, capability.report_label, capability.notes)
        )
    return lines
