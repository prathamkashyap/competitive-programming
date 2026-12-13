"""
Classification of import workflow changes.

Distinguishes no changes, source submission changes, and metadata-only
synchronization-state changes so the workflow can prepare the right pull
request without inventing source changes or empty commits.
"""

from typing import Iterable

CHANGE_NONE = "none"
CHANGE_METADATA = "metadata"
CHANGE_SOURCE = "source"

PENDING_GUARD_TERMS = ("import", "accepted", "submissions")


def classify_changes(paths: Iterable[str]) -> str:
    """
    Classify changed repository-relative paths.

    Source changes win over metadata changes when both are present. Paths
    outside the import outputs are ignored.
    """
    cleaned = [str(path).strip() for path in paths if str(path).strip()]
    if not cleaned:
        return CHANGE_NONE

    metadata = False
    for path in cleaned:
        if path.startswith("submissions/") or path.startswith("data/validation/"):
            return CHANGE_SOURCE
        if path.startswith("data/submissions/"):
            metadata = True

    return CHANGE_METADATA if metadata else CHANGE_NONE


def should_prepare_pr(kind: str) -> bool:
    """A pull request is prepared only when something actually changed."""
    return kind in (CHANGE_SOURCE, CHANGE_METADATA)


def pr_title(kind: str) -> str:
    """Pull request title for a change kind."""
    if kind == CHANGE_METADATA:
        return "Import accepted submissions: synchronization state"
    if kind == CHANGE_SOURCE:
        return "Import accepted Codeforces submissions"
    return "Submission import"


def pr_body(kind: str) -> str:
    """Pull request body for a change kind, without source text."""
    if kind == CHANGE_METADATA:
        return (
            "Metadata-only update of the submission synchronization state. "
            "The completed full-history scan timestamp (last_full_scan) is "
            "proposed in this pull request and is not persisted on the default "
            "branch until this pull request is merged. No source submissions "
            "were added."
        )
    if kind == CHANGE_SOURCE:
        return (
            "Cloud-only import of accepted Codeforces submissions prepared by "
            "the Import Accepted Submissions workflow. Imported sources were "
            "validated with every available language validator and recorded in "
            "data/validation/ledger.json before this pull request was opened. "
            "Review the archived source files, the ledger records, and the "
            "data/submissions/codeforces.json manifest before merging. This "
            "pull request is not merged automatically."
        )
    return "No repository changes."


def guard_matches_title(title: str) -> bool:
    """
    Approximate the pending-PR search.

    GitHub search terms are ANDed, so every guard term must appear in the
    title. This is a local consistency check, not a reproduction of GitHub's
    search engine.
    """
    lowered = title.lower()
    return all(term in lowered for term in PENDING_GUARD_TERMS)
