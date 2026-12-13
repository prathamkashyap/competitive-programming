"""
Python syntax validation.

Submitted source is compiled in memory only. It is never executed and no
bytecode or ``__pycache__`` files are written.
"""

import platform
import tokenize
from pathlib import Path
from typing import Dict

from .models import CompileResult


def python_toolchain() -> Dict[str, object]:
    """Identity of the running Python interpreter."""
    return {
        "interpreter": "python3",
        "version": platform.python_version(),
        "implementation": platform.python_implementation(),
        "standard": "default",
        "flags": [],
    }


def validate_python(path: Path) -> CompileResult:
    """
    Validate Python syntax with ``compile``.

    ``compile`` parses source into a code object without executing it and
    without writing bytecode to disk.
    """
    try:
        with tokenize.open(path) as handle:
            source = handle.read()
    except (OSError, SyntaxError, UnicodeDecodeError):
        return CompileResult(success=False, error="Python source could not be read")

    try:
        compile(source, str(path), "exec", dont_inherit=True)
    except SyntaxError as error:
        return CompileResult(
            success=False,
            error="Python syntax error at line %s" % (error.lineno or "unknown"),
        )
    except ValueError:
        return CompileResult(success=False, error="Python source could not be compiled")

    return CompileResult(success=True)
