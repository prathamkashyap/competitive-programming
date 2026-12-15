"""
Safe platform-language to file-extension mapping.

Only languages with a known, unambiguous extension are mapped. Unknown
languages are reported as unsupported instead of being guessed.
"""

from typing import Optional


def extension_for_language(language: Optional[str]) -> Optional[str]:
    """
    Return a file extension (including the dot) for a reported language name.

    The original language string is always preserved in metadata; this mapping
    is used only to choose a file extension.
    """
    if not language or not str(language).strip():
        return None

    name = str(language).strip().lower()

    # C++ variants: GNU C++17, Clang++17, MS C++ 2017, GNU G++20, LeetCode "cpp", HackerRank "cpp14"/"cpp20"
    if "++" in name or name == "cpp" or name.startswith("cpp"):
        return ".cpp"

    # C# must be checked before plain C.
    if "c#" in name or name == "csharp" or name.startswith("mono c#"):
        return ".cs"

    # TypeScript (LeetCode "typescript")
    if "typescript" in name or name == "ts":
        return ".ts"

    # JavaScript must be checked before Java.
    if "javascript" in name or "node.js" in name or name == "js":
        return ".js"

    if "java" in name:
        return ".java"

    if "python" in name or "pypy" in name or name.startswith("pyth"):
        return ".py"

    if "kotlin" in name:
        return ".kt"

    if "rust" in name:
        return ".rs"

    if "haskell" in name:
        return ".hs"

    if "scala" in name:
        return ".scala"

    if "pascal" in name or "delphi" in name:
        return ".pas"

    if "ocaml" in name:
        return ".ml"

    if "swift" in name:
        return ".swift"

    if "julia" in name:
        return ".jl"

    if "clojure" in name:
        return ".clj"

    if "perl" in name:
        return ".pl"

    if "ruby" in name:
        return ".rb"

    if "php" in name:
        return ".php"

    if "lua" in name:
        return ".lua"

    if "brainfuck" in name:
        return ".bf"

    if "befunge" in name:
        return ".bef"

    if name in ("mysql", "mssql", "oraclesql", "postgresql", "sql"):
        return ".sql"

    if "go" == name or name.startswith("go ") or name.startswith("golang"):
        return ".go"

    # Plain C variants: GNU C11, MS C, C99, ...
    if name == "c" or name.startswith("gnu c") or name.startswith("ms c") or name.startswith("c (") or name.startswith("c99") or name.startswith("c11"):
        return ".c"

    if name == "d" or name.startswith("d ("):
        return ".d"

    if name == "r":
        return ".r"

    return None
