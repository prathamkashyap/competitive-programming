"""
Cloud-only submission importer.

Retrieves accepted submissions from competitive programming platforms inside a
GitHub-hosted Actions runner, validates them, and prepares source files and
metadata manifests for a reviewed pull request.

Submission source text is never written to the developer machine by this
package's workflows. It is held in memory only for the duration of an import
and is never included in metadata, manifests, reports, or log output.
"""

from .models import SubmissionCandidate, SubmissionMetadata
from .platforms import CapabilityStatus, PlatformCapability, all_capabilities, get_capability
from .reporting import ImportReport

__all__ = [
    "CapabilityStatus",
    "ImportReport",
    "PlatformCapability",
    "SubmissionCandidate",
    "SubmissionMetadata",
    "all_capabilities",
    "get_capability",
]
