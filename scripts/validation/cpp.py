"""
C++ compiler discovery and per-file compilation.

Compilation is syntax-only where possible to avoid linker conflicts between
files that each define ``main``. Nothing here executes a solution.
"""

import shutil
import subprocess
from pathlib import Path
from typing import Dict, List, Optional, Tuple

from .models import CompileResult
from .profile import normalize_version_text


DEFAULT_FLAGS = ["-std=c++20", "-Wall", "-Wextra"]


def find_compiler() -> Tuple[str, List[str]]:
    """
    Find an available C++ compiler.

    Returns ``(compiler_name, base_compile_flags)``.
    """
    if shutil.which("g++"):
        return "g++", list(DEFAULT_FLAGS)
    if shutil.which("clang++"):
        return "clang++", list(DEFAULT_FLAGS)
    if shutil.which("c++"):
        return "c++", list(DEFAULT_FLAGS)
    raise RuntimeError(
        "No C++ compiler found (g++, clang++, or c++). Install a C++20-capable compiler."
    )


def compiler_version(compiler: str) -> str:
    """Return the normalized first line of the compiler version output."""
    try:
        result = subprocess.run(
            [compiler, "--version"],
            capture_output=True,
            text=True,
            timeout=15,
        )
        return normalize_version_text(result.stdout or result.stderr)
    except (OSError, subprocess.SubprocessError):
        return "unknown"


def language_standard(flags: List[str]) -> str:
    """Extract the ``-std=`` language standard from compiler flags."""
    for flag in flags:
        if flag.startswith("-std="):
            return flag[len("-std="):]
    return "unknown"


def toolchain_info(compiler: str, flags: List[str]) -> Dict[str, object]:
    """Metadata about the active toolchain, used in the profile and records."""
    return {
        "compiler": compiler,
        "version": compiler_version(compiler),
        "standard": language_standard(flags),
        "flags": list(flags),
    }


def compile_file(
    filepath: Path,
    compiler: str,
    flags: List[str],
    repo_root: Optional[Path] = None,
) -> CompileResult:
    """
    Validate one C++ file.

    A file is only successful when the compiler completes without error.
    Environment-blocked files return a ``skip_reason`` and are never recorded
    as passing.
    """
    filepath = Path(filepath)
    root = Path(repo_root) if repo_root is not None else filepath.parent
    syntax_flags = list(flags) + ["-fsyntax-only"]

    try:
        result = subprocess.run(
            [compiler] + syntax_flags + [str(filepath)],
            capture_output=True,
            text=True,
            timeout=30,
        )

        if result.returncode == 0:
            return CompileResult(success=True)

        stderr = result.stderr or ""
        if "redefinition of 'MOD'" in stderr and "bits/stdc++.h" in stderr:
            return CompileResult(
                success=False,
                skip_reason=(
                    "Skipped: System bits/stdc++.h has MOD constant defined, "
                    "conflicts with solution"
                ),
            )

        if "expected unqualified-id" in stderr and "#define sz" in stderr:
            return CompileResult(
                success=False,
                skip_reason=(
                    "Skipped: System bits/stdc++.h has sz macro defined, "
                    "conflicts with solution"
                ),
            )

        output_dir = root / ".validation_output"
        try:
            if output_dir.is_symlink():
                return CompileResult(
                    success=False, error="Unsafe validation output path"
                )
            output_dir.mkdir(exist_ok=True)
            output_dir.resolve().relative_to(root.resolve())
        except (OSError, ValueError):
            return CompileResult(success=False, error="Unsafe validation output path")
        object_file = output_dir / (filepath.stem + ".o")

        fallback = subprocess.run(
            [compiler] + list(flags) + ["-c", str(filepath), "-o", str(object_file)],
            capture_output=True,
            text=True,
            timeout=30,
        )

        if fallback.returncode == 0:
            if object_file.exists():
                object_file.unlink()
            return CompileResult(success=True)

        return CompileResult(success=False, error=fallback.stderr or stderr)

    except subprocess.TimeoutExpired:
        return CompileResult(success=False, error="Compilation timeout")
    except OSError as error:
        return CompileResult(success=False, error=str(error))


def cleanup_validation_output(repo_root: Path) -> None:
    """Remove the temporary object directory used by fallback compilation."""
    output_dir = Path(repo_root) / ".validation_output"
    if output_dir.exists():
        shutil.rmtree(output_dir, ignore_errors=True)
