"""
Execution environment policy for submission source retrieval.

These checks prevent accidental local retrieval. They rely on environment
variables and are therefore a policy guard, not a cryptographic proof of
runner identity.
"""

import os
from typing import Mapping, Optional


class LocalExecutionError(Exception):
    """Raised when source retrieval is attempted outside a GitHub-hosted runner."""


def require_github_hosted_runner(
    environ: Optional[Mapping[str, str]] = None,
) -> None:
    """
    Reject source retrieval outside a GitHub-hosted Actions runner.

    Dry runs are included: a dry run performs no persistent writes, but it still
    retrieves source over the network and must stay in the cloud.
    """
    env = os.environ if environ is None else environ

    if env.get("GITHUB_ACTIONS") != "true":
        raise LocalExecutionError(
            "Source retrieval is restricted to GitHub Actions "
            "(GITHUB_ACTIONS=true); local retrieval is not permitted."
        )

    if env.get("RUNNER_ENVIRONMENT") != "github-hosted":
        raise LocalExecutionError(
            "Source retrieval requires a GitHub-hosted runner "
            "(RUNNER_ENVIRONMENT=github-hosted); self-hosted and local "
            "execution are not permitted."
        )
