"""
Source discovery, metadata derivation, and git change parsing.
"""

import os
from pathlib import Path, PurePosixPath
from typing import Dict, Iterable, List, Optional, Sequence

from .models import FileChange


CPP_EXTENSIONS = {".cpp", ".cc", ".cxx"}

EXTENSION_LANGUAGES = {
    ".cpp": "cpp",
    ".cc": "cpp",
    ".cxx": "cpp",
    ".py": "python",
    ".java": "java",
    ".js": "javascript",
    ".c": "c",
    ".kt": "kotlin",
    ".rs": "rust",
    ".hs": "haskell",
    ".scala": "scala",
    ".pas": "pascal",
    ".ml": "ocaml",
    ".swift": "swift",
    ".jl": "julia",
    ".clj": "clojure",
    ".pl": "perl",
    ".rb": "ruby",
    ".php": "php",
    ".lua": "lua",
    ".bf": "brainfuck",
    ".bef": "befunge",
    ".go": "go",
    ".cs": "csharp",
    ".ts": "typescript",
    ".sql": "sql",
    ".d": "d",
    ".r": "r",
}
SOURCE_EXTENSIONS = set(EXTENSION_LANGUAGES)

IGNORE_DIRS = {
    ".git",
    "assets",
    "badges",
    "data",
    "docs",
    "scripts",
    "submissions",
    "tests",
    "__pycache__",
    ".vscode",
    ".cph",
    "node_modules",
    "venv",
    ".venv",
    "env",
}

PLATFORM_DIRS = {
    "codeforces",
    "leetcode",
    "codechef",
    "hackerearth",
    "hackerrank",
    "geeksforgeeks",
}


def is_cpp_file(path: Path) -> bool:
    """True for supported C++ source extensions."""
    return path.suffix.lower() in CPP_EXTENSIONS


def is_source_file(path: Path) -> bool:
    """True for a known source extension (not necessarily a supported validator)."""
    return path.suffix.lower() in SOURCE_EXTENSIONS


def language_for_extension(extension: str) -> Optional[str]:
    """Return the language family for a source extension, if known."""
    return EXTENSION_LANGUAGES.get(str(extension).lower())


def should_ignore_dir(dirpath: Path) -> bool:
    """Check whether a directory is outside the validated source population."""
    return dirpath.name in IGNORE_DIRS or dirpath.name.startswith(".")


def iter_cpp_files(
    repo_root: Path,
    roots: Optional[Sequence[str]] = None,
    ignore_dirs: Optional[Iterable[str]] = None,
) -> List[Path]:
    """Find C++ files under the repository or explicit roots."""
    return _iter_files(repo_root, CPP_EXTENSIONS, roots, ignore_dirs)


def iter_source_files(
    repo_root: Path,
    roots: Optional[Sequence[str]] = None,
    ignore_dirs: Optional[Iterable[str]] = None,
    extensions: Optional[Iterable[str]] = None,
) -> List[Path]:
    """Find known source files under the repository or explicit roots."""
    return _iter_files(
        repo_root,
        set(extensions) if extensions is not None else SOURCE_EXTENSIONS,
        roots,
        ignore_dirs,
    )


def _iter_files(
    repo_root: Path,
    extensions: Iterable[str],
    roots: Optional[Sequence[str]] = None,
    ignore_dirs: Optional[Iterable[str]] = None,
) -> List[Path]:
    """
    Find files with the given extensions under the repository or explicit roots.

    Explicit roots (for example ``submissions``) are scanned even when the same
    directory is ignored during a normal repository-wide scan.
    """
    repo_root = Path(repo_root)
    wanted = {str(extension).lower() for extension in extensions}
    ignore = set(ignore_dirs) if ignore_dirs is not None else set(IGNORE_DIRS)
    found: List[Path] = []

    if roots:
        start_dirs = []
        for root in roots:
            candidate = (repo_root / root).resolve()
            try:
                candidate.relative_to(repo_root.resolve())
            except ValueError:
                raise ValueError("Scan root escapes repository: %s" % root)
            if candidate.is_dir():
                start_dirs.append(candidate)
    else:
        start_dirs = [repo_root]

    for start in start_dirs:
        for current, dirs, files in os.walk(start):
            current_path = Path(current)
            dirs[:] = [
                name
                for name in dirs
                if name not in ignore and not name.startswith(".")
            ]
            for filename in files:
                filepath = current_path / filename
                if filepath.suffix.lower() in wanted:
                    found.append(filepath)

    return sorted(found)


def normalize_relative(path: Path, repo_root: Path) -> str:
    """Return a normalized POSIX path relative to the repository root."""
    return Path(path).resolve().relative_to(Path(repo_root).resolve()).as_posix()


def derive_target_metadata(relative_path: str) -> Dict[str, Optional[str]]:
    """
    Derive platform, language, and submission identity from a repository path.

    Submission IDs are only taken from the archive layout
    ``submissions/<platform>/<problem>/<submission-id>.<ext>``.
    """
    parts = PurePosixPath(relative_path).parts
    platform = "unknown"

    if len(parts) >= 2 and parts[0] == "submissions" and parts[1] in PLATFORM_DIRS:
        platform = parts[1]
    elif parts and parts[0] in PLATFORM_DIRS:
        platform = parts[0]

    submission_id: Optional[str] = None
    if len(parts) >= 4 and parts[0] == "submissions":
        submission_id = PurePosixPath(relative_path).stem

    language = language_for_extension(PurePosixPath(relative_path).suffix) or "unknown"

    return {
        "platform": platform,
        "language": language,
        "submission_id": submission_id,
    }


def parse_name_status(data: bytes) -> List[FileChange]:
    """
    Parse ``git diff --name-status`` output.

    Supports NUL-separated output (``-z``) and tab-separated text lines.
    """
    if not data:
        return []

    changes: List[FileChange] = []

    if b"\0" in data:
        tokens = [token.decode("utf-8", "surrogateescape") for token in data.split(b"\0") if token]
        index = 0
        while index < len(tokens):
            status = tokens[index]
            index += 1
            if not status:
                continue
            code = status[:1].upper()
            if code in ("R", "C"):
                if index + 1 >= len(tokens):
                    break
                old_path = tokens[index]
                new_path = tokens[index + 1]
                index += 2
                changes.append(FileChange(status=status, path=new_path, old_path=old_path))
            else:
                if index >= len(tokens):
                    break
                path = tokens[index]
                index += 1
                changes.append(FileChange(status=status, path=path))
        return changes

    for line in data.decode("utf-8", "surrogateescape").splitlines():
        if not line.strip():
            continue
        fields = line.split("\t")
        status = fields[0]
        code = status[:1].upper()
        if code in ("R", "C") and len(fields) >= 3:
            changes.append(FileChange(status=status, path=fields[2], old_path=fields[1]))
        elif len(fields) >= 2:
            changes.append(FileChange(status=status, path=fields[1]))
    return changes


def read_name_status(path: Path) -> List[FileChange]:
    """Read a name-status diff file produced by the workflow."""
    return parse_name_status(Path(path).read_bytes())
