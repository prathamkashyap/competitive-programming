#!/usr/bin/env python3
"""
Multi-language incremental source validation.

Usage:
    python3 scripts/validate_sources.py
    python3 scripts/validate_sources.py --changed-files changes.bin
    python3 scripts/validate_sources.py --path submissions
    python3 scripts/validate_sources.py --force

The persistent ledger lives at data/validation/ledger.json by default and
contains metadata only. Submitted source is never executed and never printed.
"""

import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.validation.cli import main  # noqa: E402


if __name__ == "__main__":
    sys.exit(main())
