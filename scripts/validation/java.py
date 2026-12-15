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


_LEETCODE_JAVA_HELPERS = {
    "ListNode": (
        "public class ListNode {\n"
        "    public int val;\n"
        "    public ListNode next;\n"
        "    public ListNode() {}\n"
        "    public ListNode(int val) { this.val = val; }\n"
        "    public ListNode(int val, ListNode next) { this.val = val; this.next = next; }\n"
        "}\n"
    ),
    "TreeNode": (
        "public class TreeNode {\n"
        "    public int val;\n"
        "    public TreeNode left;\n"
        "    public TreeNode right;\n"
        "    public TreeNode() {}\n"
        "    public TreeNode(int val) { this.val = val; }\n"
        "    public TreeNode(int val, TreeNode left, TreeNode right) {\n"
        "        this.val = val; this.left = left; this.right = right;\n"
        "    }\n"
        "}\n"
    ),
    "Node": (
        "import java.util.*;\n"
        "public class Node {\n"
        "    public int val;\n"
        "    public boolean isLeaf;\n"
        "    public List<Node> neighbors;\n"
        "    public List<Node> children;\n"
        "    public Node left, right, next, random, topLeft, topRight, bottomLeft, bottomRight;\n"
        "    public Node() {}\n"
        "    public Node(int val) { this.val = val; this.neighbors = new ArrayList<>(); }\n"
        "    public Node(int val, List<Node> neighbors) { this.val = val; this.neighbors = neighbors; }\n"
        "    public Node(boolean val, boolean isLeaf) { this.isLeaf = isLeaf; }\n"
        "}\n"
    ),
    "GuessGame": (
        "public class GuessGame {\n"
        "    protected int guess(int num) { return 0; }\n"
        "}\n"
    ),
    "VersionControl": (
        "public class VersionControl {\n"
        "    protected boolean isBadVersion(int version) { return false; }\n"
        "}\n"
    ),
}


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
    path = Path(path)
    try:
        source = path.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError):
        return CompileResult(success=False, error="Java source could not be read")

    package = declared_package(source)
    public_type = public_type_name(source)
    is_snippet_platform = "leetcode" in path.parts or "hackerrank" in path.parts

    with tempfile.TemporaryDirectory(prefix="submission-java-") as temporary:
        workspace = Path(temporary)
        source_root = workspace / "src"
        target_dir = source_root / Path(*package.split(".")) if package else source_root
        target_dir.mkdir(parents=True, exist_ok=True)

        compiled_source = source
        if is_snippet_platform and not package:
            masked = mask_java_non_code(source)
            if not re.search(r"\b(?:class|interface|enum|record)\s+\w+", masked):
                compiled_source = "public class Solution {\n" + compiled_source + "\n}\n"
                public_type = "Solution"
            if "import java.util." not in masked:
                compiled_source = "import java.util.*;\nimport java.math.*;\n" + compiled_source
            for helper_name, helper_code in _LEETCODE_JAVA_HELPERS.items():
                if re.search(r"\b%s\b" % helper_name, masked) and not re.search(
                    r"\bclass\s+%s\b" % helper_name, masked
                ):
                    (target_dir / ("%s.java" % helper_name)).write_text(
                        helper_code, encoding="utf-8", newline=""
                    )

        filename = "%s.java" % (public_type or path.stem)
        target = target_dir / filename
        target.write_text(compiled_source, encoding="utf-8", newline="")

        classes = workspace / "classes"
        classes.mkdir()

        cmd = [javac] + list(DEFAULT_JAVAC_FLAGS)
        if is_snippet_platform and not package:
            cmd += ["-sourcepath", str(target_dir)]
        cmd += ["-d", str(classes), str(target)]

        try:
            result = runner(
                cmd,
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
