"""
Java compilation validation.

The submitted file is copied into an isolated temporary directory using its
declared package structure and public type name, compiled with ``javac``, and
never executed. Annotation processing is disabled.
"""

import re
import subprocess
import tempfile
from pathlib import Path
from typing import Callable, Dict, Optional

from .models import CompileResult
from .profile import normalize_version_text


PACKAGE_PATTERN = re.compile(
    r"^\s*package\s+([A-Za-z_$][\w$]*(?:\.[A-Za-z_$][\w$]*)*)\s*;",
    re.MULTILINE,
)
PUBLIC_TYPE_PATTERN = re.compile(
    r"^\s*public\s+(?:final\s+|abstract\s+|sealed\s+|non-sealed\s+|strictfp\s+)*"
    r"(?:class|interface|enum|record|@interface)\s+([A-Za-z_$][\w$]*)",
    re.MULTILINE,
)

DEFAULT_JAVAC_FLAGS = ["-proc:none"]


def java_toolchain(javac: str = "javac") -> Dict[str, object]:
    """Identity of the javac compiler."""
    version = "unknown"
    try:
        result = subprocess.run(
            [javac, "-version"],
            capture_output=True,
            text=True,
            timeout=15,
        )
        version = normalize_version_text(result.stderr or result.stdout)
    except (OSError, subprocess.SubprocessError):
        pass
    return {
        "compiler": "javac",
        "version": version,
        "standard": "default",
        "flags": list(DEFAULT_JAVAC_FLAGS),
    }


def mask_java_non_code(source: str) -> str:
    """
    Blank comments and string/char/text-block literals while preserving newlines.

    A small state machine is used instead of delimiter stripping so that comment
    markers inside strings and escaped delimiters are handled correctly.
    """
    chars = list(source)
    length = len(chars)
    index = 0
    state = "code"

    def blank(position: int) -> None:
        if chars[position] != "\n":
            chars[position] = " "

    while index < length:
        if state == "code":
            if source.startswith("//", index):
                blank(index)
                blank(index + 1)
                index += 2
                state = "line_comment"
            elif source.startswith("/*", index):
                blank(index)
                blank(index + 1)
                index += 2
                state = "block_comment"
            elif source.startswith('"""', index):
                blank(index)
                blank(index + 1)
                blank(index + 2)
                index += 3
                state = "text_block"
            elif chars[index] == '"':
                blank(index)
                index += 1
                state = "string"
            elif chars[index] == "'":
                blank(index)
                index += 1
                state = "char"
            else:
                index += 1

        elif state == "line_comment":
            if chars[index] == "\n":
                state = "code"
            else:
                blank(index)
            index += 1

        elif state == "block_comment":
            if source.startswith("*/", index):
                blank(index)
                blank(index + 1)
                index += 2
                state = "code"
            else:
                blank(index)
                index += 1

        elif state in ("string", "char"):
            delimiter = '"' if state == "string" else "'"
            if chars[index] == "\\":
                blank(index)
                if index + 1 < length:
                    blank(index + 1)
                    index += 2
                else:
                    index += 1
            elif chars[index] == delimiter:
                blank(index)
                index += 1
                state = "code"
            else:
                blank(index)
                index += 1

        elif state == "text_block":
            if chars[index] == "\\":
                blank(index)
                if index + 1 < length:
                    blank(index + 1)
                    index += 2
                else:
                    index += 1
            elif source.startswith('"""', index):
                blank(index)
                blank(index + 1)
                blank(index + 2)
                index += 3
                state = "code"
            else:
                blank(index)
                index += 1

    return "".join(chars)


def declared_package(source: str) -> Optional[str]:
    match = PACKAGE_PATTERN.search(mask_java_non_code(source))
    return match.group(1) if match else None


def public_type_name(source: str) -> Optional[str]:
    match = PUBLIC_TYPE_PATTERN.search(mask_java_non_code(source))
    return match.group(1) if match else None


def validate_java(
    path: Path,
    javac: str = "javac",
    runner: Callable[..., object] = subprocess.run,
    timeout: int = 60,
) -> CompileResult:
    """
    Compile one Java source file in an isolated temporary directory.

    The archive file is copied, never modified. Package directories and the
    public type filename are reconstructed so ``javac`` accepts the source.
    """
    try:
        source = Path(path).read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError):
        return CompileResult(success=False, error="Java source could not be read")

    package = declared_package(source)
    public_type = public_type_name(source)

    with tempfile.TemporaryDirectory(prefix="submission-java-") as temporary:
        workspace = Path(temporary)
        source_root = workspace / "src"
        target_dir = source_root / Path(*package.split(".")) if package else source_root
        target_dir.mkdir(parents=True, exist_ok=True)

        filename = "%s.java" % (public_type or Path(path).stem)
        target = target_dir / filename
        target.write_text(source, encoding="utf-8", newline="")

        classes = workspace / "classes"
        classes.mkdir()

        try:
            result = runner(
                [javac] + list(DEFAULT_JAVAC_FLAGS) + ["-d", str(classes), str(target)],
                capture_output=True,
                text=True,
                timeout=timeout,
            )
        except (OSError, subprocess.SubprocessError):
            return CompileResult(
                success=False,
                skip_reason="Java compiler could not be executed",
            )

        if getattr(result, "returncode", 1) == 0:
            return CompileResult(success=True)
        return CompileResult(success=False, error="Java compilation failed")
