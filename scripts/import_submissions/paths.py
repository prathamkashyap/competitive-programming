"""
Safe repository path generation for imported submissions.

The archive layout is:

    submissions/<platform>/<problem-id>/<submission-id>.<extension>

Every component is sanitized so platform-supplied values cannot escape the
archive directory or contain path separators.
"""

import re
from pathlib import Path
from typing import Union

MAX_COMPONENT_LENGTH = 80
_UNSAFE_CHARS = re.compile(r"[^A-Za-z0-9._-]+")
_REPEATED_DASHES = re.compile(r"-{2,}")
_EXTENSION = re.compile(r"^\.[A-Za-z0-9]+$")

PathLike = Union[str, Path]


def sanitize_component(value: object, fallback: str = "unknown") -> str:
    """
    Sanitize one path component.

    Path separators, whitespace, and any other unsafe characters are collapsed
    to a single dash. Leading/trailing dots, dashes, and underscores are
    removed so ``.`` and ``..`` cannot survive.
    """
    raw = "" if value is None else str(value).strip()
    cleaned = _UNSAFE_CHARS.sub("-", raw)
    cleaned = _REPEATED_DASHES.sub("-", cleaned)
    cleaned = cleaned.strip(".-_")
    if len(cleaned) > MAX_COMPONENT_LENGTH:
        cleaned = cleaned[:MAX_COMPONENT_LENGTH].strip(".-_")
    if not cleaned or cleaned in (".", ".."):
        return fallback
    return cleaned


def build_submission_path(
    platform: str,
    problem_id: str,
    submission_id: str,
    extension: str,
    repo_root: PathLike = ".",
) -> Path:
    """
    Build the archive path for one submission.

    Raises ValueError for an invalid extension or if the resulting path would
    escape the ``submissions/`` archive root.
    """
    if not extension or not _EXTENSION.match(extension):
        raise ValueError("Invalid source extension: %r" % (extension,))

    root = Path(repo_root)
    archive_root = root / "submissions"
    platform_part = sanitize_component(platform)
    problem_part = sanitize_component(problem_id)
    submission_part = sanitize_component(submission_id)

    path = archive_root / platform_part / problem_part / (submission_part + extension)

    try:
        resolved = path.resolve()
        archive_resolved = archive_root.resolve()
        if not resolved.is_relative_to(archive_resolved):
            raise ValueError("Generated path escapes the submissions archive")
    except AttributeError:  # pragma: no cover - Python < 3.9
        resolved_parts = path.resolve().parts
        archive_parts = archive_root.resolve().parts
        if resolved_parts[: len(archive_parts)] != archive_parts:
            raise ValueError("Generated path escapes the submissions archive")

    return path


def relative_path(path: Path, repo_root: PathLike) -> str:
    """Return a POSIX-style path relative to the repository root."""
    return path.relative_to(Path(repo_root)).as_posix()
