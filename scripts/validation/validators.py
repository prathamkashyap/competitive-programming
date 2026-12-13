"""
Language validator registry and context construction.

Each language has independent rules, toolchain identity, profile, and
implementation files. A change to one language validator therefore does not
invalidate records for the others.
"""

import platform
import shutil
from dataclasses import dataclass
from pathlib import Path
from typing import Any, Callable, Dict, Optional, Sequence, Tuple

from .cpp import compile_file, find_compiler, toolchain_info
from .java import DEFAULT_JAVAC_FLAGS, java_toolchain, validate_java
from .models import CompileResult
from .profile import build_profile, compute_implementation_hash, profile_fingerprint
from .python_lang import python_toolchain, validate_python


@dataclass(frozen=True)
class ValidatorSpec:
    """Static description of one language validator."""

    language: str
    display_name: str
    extensions: Tuple[str, ...]
    validator_version: str
    rules: Dict[str, Any]


@dataclass(frozen=True)
class ValidatorContext:
    """Runtime validator configuration for one language."""

    language: str
    profile: Optional[Dict[str, Any]]
    toolchain: Dict[str, Any]
    validator_version: str
    validate_fn: Optional[Callable[[Path], CompileResult]] = None
    available: bool = True
    unavailable_reason: str = ""

    @property
    def fingerprint(self) -> str:
        return profile_fingerprint(self.profile) if self.profile else ""


REGISTRY: Dict[str, ValidatorSpec] = {
    "cpp": ValidatorSpec(
        language="cpp",
        display_name="C++",
        extensions=(".cpp", ".cc", ".cxx"),
        validator_version="2.1.0",
        rules={
            "language": "cpp",
            "extensions": [".cpp", ".cc", ".cxx"],
            "standard": "c++20",
            "flags": ["-std=c++20", "-Wall", "-Wextra"],
            "syntax_only_preferred": True,
        },
    ),
    "python": ValidatorSpec(
        language="python",
        display_name="Python",
        extensions=(".py",),
        validator_version="1.0.0",
        rules={
            "language": "python",
            "extensions": [".py"],
            "mode": "compile",
            "execute": False,
            "write_bytecode": False,
        },
    ),
    "java": ValidatorSpec(
        language="java",
        display_name="Java",
        extensions=(".java",),
        validator_version="1.0.0",
        rules={
            "language": "java",
            "extensions": [".java"],
            "compiler": "javac",
            "annotation_processing": False,
            "execute": False,
            "preserve_package_structure": True,
            "isolated_temp_directory": True,
        },
    ),
}

SUPPORTED_LANGUAGES: Tuple[str, ...] = tuple(REGISTRY)


def registered_languages() -> Tuple[str, ...]:
    """All languages with a registered validator implementation."""
    return SUPPORTED_LANGUAGES


def get_spec(language: str) -> Optional[ValidatorSpec]:
    return REGISTRY.get((language or "").lower())


_SHARED_IMPLEMENTATION_FILES = (
    "scripts/validation/models.py",
    "scripts/validation/profile.py",
    "scripts/validation/discovery.py",
    "scripts/validation/ledger.py",
    "scripts/validation/runner.py",
    "scripts/validation/cli.py",
    "scripts/validate_sources.py",
)

_LANGUAGE_IMPLEMENTATION_FILES = {
    "cpp": ("scripts/validation/cpp.py", "scripts/validate_cpp.py"),
    "python": ("scripts/validation/python_lang.py",),
    "java": ("scripts/validation/java.py",),
}


def implementation_files_for(language: str, repo_root: Path) -> Dict[str, Path]:
    """
    Map stable relative names to implementation files for one language.

    Only shared core files and that language's own validator files are
    included, so editing another language's validator cannot invalidate it.
    """
    repo_root = Path(repo_root)
    names = list(_SHARED_IMPLEMENTATION_FILES) + list(
        _LANGUAGE_IMPLEMENTATION_FILES.get(language, ())
    )
    return {name: repo_root / name for name in names}


def _unavailable(
    language: str,
    reason: str,
    validator_version: str,
) -> ValidatorContext:
    return ValidatorContext(
        language=language,
        profile=None,
        toolchain={},
        validator_version=validator_version,
        validate_fn=None,
        available=False,
        unavailable_reason=reason,
    )


def build_validator_contexts(
    repo_root: Path,
    languages: Optional[Sequence[str]] = None,
) -> Dict[str, ValidatorContext]:
    """
    Build validator contexts for the requested languages.

    Unavailable toolchains produce an explicit unavailable context rather than
    an error or a passing result.
    """
    repo_root = Path(repo_root)
    selected = list(languages) if languages else list(REGISTRY)
    os_name = platform.system().lower()
    machine = platform.machine().lower()
    contexts: Dict[str, ValidatorContext] = {}

    for language in selected:
        spec = REGISTRY.get(language.lower())
        if spec is None:
            continue
        implementation_hash = compute_implementation_hash(
            implementation_files_for(spec.language, repo_root)
        )

        if spec.language == "cpp":
            try:
                compiler, flags = find_compiler()
            except RuntimeError as error:
                contexts[spec.language] = _unavailable(
                    spec.language, str(error), spec.validator_version
                )
                continue
            toolchain = toolchain_info(compiler, flags)
            profile = build_profile(
                validator_version=spec.validator_version,
                compiler=compiler,
                compiler_version=str(toolchain["version"]),
                standard=str(toolchain["standard"]),
                flags=flags,
                implementation_sha256=implementation_hash,
                os_name=os_name,
                machine=machine,
                language_rules=spec.rules,
                language=spec.language,
            )
            contexts[spec.language] = ValidatorContext(
                language=spec.language,
                profile=profile,
                toolchain=toolchain,
                validator_version=spec.validator_version,
                validate_fn=(
                    lambda path, compiler=compiler, flags=flags: compile_file(
                        path, compiler, flags, repo_root
                    )
                ),
            )

        elif spec.language == "python":
            toolchain = python_toolchain()
            profile = build_profile(
                validator_version=spec.validator_version,
                compiler="python3",
                compiler_version=str(toolchain["version"]),
                standard="default",
                flags=[],
                implementation_sha256=implementation_hash,
                os_name=os_name,
                machine=machine,
                language_rules=spec.rules,
                language=spec.language,
            )
            contexts[spec.language] = ValidatorContext(
                language=spec.language,
                profile=profile,
                toolchain=toolchain,
                validator_version=spec.validator_version,
                validate_fn=validate_python,
            )

        elif spec.language == "java":
            javac = shutil.which("javac")
            if not javac:
                contexts[spec.language] = _unavailable(
                    spec.language,
                    "Java compiler (javac) is not available",
                    spec.validator_version,
                )
                continue
            toolchain = java_toolchain(javac)
            profile = build_profile(
                validator_version=spec.validator_version,
                compiler="javac",
                compiler_version=str(toolchain["version"]),
                standard="default",
                flags=list(DEFAULT_JAVAC_FLAGS),
                implementation_sha256=implementation_hash,
                os_name=os_name,
                machine=machine,
                language_rules=spec.rules,
                language=spec.language,
            )
            contexts[spec.language] = ValidatorContext(
                language=spec.language,
                profile=profile,
                toolchain=toolchain,
                validator_version=spec.validator_version,
                validate_fn=(
                    lambda path, javac=javac: validate_java(path, javac=javac)
                ),
            )

    return contexts
