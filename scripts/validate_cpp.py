#!/usr/bin/env python3
"""
C++-only compatibility wrapper for the multi-language validator.

Equivalent to:

    python3 scripts/validate_sources.py --language cpp ...

The persistent ledger lives at data/validation/ledger.json by default and
contains metadata only. Source is never executed and never printed.
"""

import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.validation.cli import main as _cli_main  # noqa: E402
from scripts.validation.cpp import compile_file, find_compiler  # noqa: E402,F401


def main(argv=None) -> int:
    arguments = list(argv) if argv is not None else sys.argv[1:]
    return _cli_main(["--language", "cpp"] + arguments)


if __name__ == "__main__":
    sys.exit(main())
