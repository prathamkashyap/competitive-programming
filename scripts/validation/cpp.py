"""
C++ compiler discovery and per-file compilation.

Compilation is syntax-only where possible to avoid linker conflicts between
files that each define ``main``. Nothing here executes a solution.
"""

import re
import shutil
import subprocess
import tempfile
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


_LEETCODE_PRELUDE = """#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <deque>
#include <exception>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
using namespace std;
#if !defined(__GLIBCXX__)
template <typename T>
inline T __gcd(T a, T b) { return std::gcd(a, b); }
#endif
"""

_LEETCODE_LIST_NODE = """
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
"""

_LEETCODE_TREE_NODE = """
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
"""

_LEETCODE_NODE = """
class Node {
public:
    int val = 0;
    int data = 0;
    bool isLeaf = false;
    vector<Node*> neighbors;
    vector<Node*> children;
    Node* left = nullptr;
    Node* right = nullptr;
    Node* next = nullptr;
    Node* prev = nullptr;
    Node* bottom = nullptr;
    Node* random = nullptr;
    Node* arb = nullptr;
    Node* topLeft = nullptr;
    Node* topRight = nullptr;
    Node* bottomLeft = nullptr;
    Node* bottomRight = nullptr;
    Node() = default;
    Node(int _val) : val(_val), data(_val) {}
    Node(int _val, vector<Node*> _neighbors) : val(_val), data(_val), neighbors(_neighbors) {}
    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), data(_val), left(_left), right(_right), next(_next) {}
    Node(bool _val, bool _isLeaf) : val(_val), data(_val), isLeaf(_isLeaf) {}
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight)
        : val(_val), data(_val), isLeaf(_isLeaf), topLeft(_topLeft), topRight(_topRight),
          bottomLeft(_bottomLeft), bottomRight(_bottomRight) {}
};
"""


def _strip_cpp_comments(source: str) -> str:
    stripped = re.sub(r"/\*.*?\*/", "", source, flags=re.DOTALL)
    return re.sub(r"//.*", "", stripped)


def _build_leetcode_wrapper(filepath: Path) -> Optional[str]:
    if not any(p in filepath.parts for p in ("leetcode", "hackerrank", "geeksforgeeks", "codechef")):
        return None
    try:
        source = filepath.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError):
        return None

    code = _strip_cpp_comments(source)
    if re.search(r"^\s*#\s*include\b", code, flags=re.MULTILINE):
        return None

    parts = [_LEETCODE_PRELUDE]
    if re.search(r"\bListNode\b", code) and not re.search(r"\b(?:struct|class)\s+ListNode\b", code):
        parts.append(_LEETCODE_LIST_NODE)
    if re.search(r"\bTreeNode\b", code) and not re.search(r"\b(?:struct|class)\s+TreeNode\b", code):
        parts.append(_LEETCODE_TREE_NODE)
    if re.search(r"\bNode\b", code) and not re.search(r"\b(?:struct|class)\s+Node\b", code):
        parts.append(_LEETCODE_NODE)
    if re.search(r"\bguess\s*\(", code) and not re.search(r"\bint\s+guess\s*\(", code):
        parts.append("int guess(int num);\n")
    if re.search(r"\bisBadVersion\s*\(", code) and not re.search(r"\bbool\s+isBadVersion\s*\(", code):
        parts.append("bool isBadVersion(int version);\n")
    parts.append(source)
    return "\n".join(parts)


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
    wrapper_source = _build_leetcode_wrapper(filepath)

    try:
        if wrapper_source is not None:
            with tempfile.TemporaryDirectory(prefix="validation-cpp-") as tmp_dir:
                wrapped_path = Path(tmp_dir) / filepath.name
                wrapped_path.write_text(wrapper_source, encoding="utf-8")
                result = subprocess.run(
                    [compiler] + syntax_flags + [str(wrapped_path)],
                    capture_output=True,
                    text=True,
                    timeout=30,
                )
                if result.returncode == 0:
                    return CompileResult(success=True)
                return CompileResult(success=False, error=result.stderr)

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

        if "boost/" in stderr and (
            "No such file or directory" in stderr or "file not found" in stderr
        ):
            return CompileResult(
                success=False,
                skip_reason=(
                    "Skipped: Boost C++ headers are not installed in this environment"
                ),
            )

        if "boost/" in stderr and (
            "No such file or directory" in stderr or "file not found" in stderr
        ):
            return CompileResult(
                success=False,
                skip_reason=(
                    "Skipped: Boost C++ headers are not installed in this environment"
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
