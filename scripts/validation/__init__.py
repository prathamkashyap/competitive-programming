"""
Incremental, content-aware code validation.

The package keeps a durable ledger of successfully validated file versions so
that unchanged files are skipped across workflow executions. Ledger records
contain metadata only; source code is never written into a ledger.
"""

from .ledger import (
    DEFAULT_LEDGER_RELATIVE_PATH,
    LEDGER_SCHEMA_VERSION,
    LEGACY_CPP_LEDGER_RELATIVE_PATH,
    LedgerError,
    ValidationLedger,
    load_ledger,
    merge_ledger_documents,
)
from .models import (
    CompileResult,
    FileChange,
    ValidationOutcome,
    ValidationReport,
    ValidationTarget,
)
from .profile import (
    LANGUAGE_RULES,
    VALIDATOR_VERSION,
    build_profile,
    compute_implementation_hash,
    profile_fingerprint,
)
from .validators import (
    REGISTRY,
    SUPPORTED_LANGUAGES,
    ValidatorContext,
    ValidatorSpec,
    build_validator_contexts,
    get_spec,
    implementation_files_for,
    registered_languages,
)

__all__ = [
    "CompileResult",
    "DEFAULT_LEDGER_RELATIVE_PATH",
    "FileChange",
    "LEDGER_SCHEMA_VERSION",
    "LEGACY_CPP_LEDGER_RELATIVE_PATH",
    "LANGUAGE_RULES",
    "LedgerError",
    "REGISTRY",
    "SUPPORTED_LANGUAGES",
    "VALIDATOR_VERSION",
    "ValidationLedger",
    "ValidationOutcome",
    "ValidationReport",
    "ValidationTarget",
    "ValidatorContext",
    "ValidatorSpec",
    "build_profile",
    "build_validator_contexts",
    "compute_implementation_hash",
    "get_spec",
    "implementation_files_for",
    "load_ledger",
    "merge_ledger_documents",
    "profile_fingerprint",
    "registered_languages",
]
