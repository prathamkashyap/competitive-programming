"""
Validation profile fingerprinting.

A profile describes everything that can change whether a previous successful
validation is still meaningful: validator implementation, language rules,
compiler identity and version, language standard, flags, and the host
toolchain. Unrelated documentation changes are not part of the profile.
"""

import hashlib
import json
from pathlib import Path
from typing import Any, Dict, Mapping, Optional, Sequence


VALIDATOR_VERSION = "2.0.0"

LANGUAGE_RULES: Dict[str, Any] = {
    "language": "cpp",
    "extensions": [".cpp", ".cc", ".cxx"],
    "standard": "c++20",
    "flags": ["-Wall", "-Wextra"],
    "syntax_only_preferred": True,
}


def canonical_json(data: Any) -> str:
    """Deterministic JSON used for fingerprint inputs."""
    return json.dumps(data, sort_keys=True, separators=(",", ":"), ensure_ascii=True)


def compute_fingerprint(data: Any) -> str:
    """SHA-256 of a deterministic JSON representation."""
    return hashlib.sha256(canonical_json(data).encode("utf-8")).hexdigest()


def normalize_version_text(text: Optional[str]) -> str:
    """Normalize compiler version output to a stable single line."""
    if not text:
        return ""
    first_line = str(text).strip().splitlines()[0] if str(text).strip() else ""
    return " ".join(first_line.split())


def compute_implementation_hash(files: Mapping[str, Path]) -> str:
    """
    Hash validator implementation files.

    ``files`` maps a stable relative name to a local path so the digest does not
    depend on the checkout directory.
    """
    digest = hashlib.sha256()
    for name in sorted(files):
        path = Path(files[name])
        digest.update(name.encode("utf-8"))
        digest.update(b"\0")
        try:
            digest.update(path.read_bytes())
        except OSError:
            digest.update(b"<unreadable>")
        digest.update(b"\0")
    return digest.hexdigest()


def build_profile(
    validator_version: str,
    compiler: str,
    compiler_version: str,
    standard: str,
    flags: Sequence[str],
    implementation_sha256: str,
    os_name: str,
    machine: str,
    language_rules: Optional[Mapping[str, Any]] = None,
    language: str = "cpp",
) -> Dict[str, Any]:
    """Build the profile document that is fingerprinted and stored in records."""
    rules = dict(language_rules) if language_rules is not None else dict(LANGUAGE_RULES)
    return {
        "language": language,
        "validator_version": validator_version,
        "compiler": compiler,
        "compiler_version": normalize_version_text(compiler_version),
        "standard": standard,
        "flags": list(flags),
        "language_rules": rules,
        "implementation_sha256": implementation_sha256,
        "os": os_name,
        "machine": machine,
    }


def profile_fingerprint(profile: Mapping[str, Any]) -> str:
    """Deterministic fingerprint for a profile document."""
    return compute_fingerprint(dict(profile))
