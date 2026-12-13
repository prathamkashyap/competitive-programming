"""
Command line interface for multi-language incremental validation.
"""

import argparse
import json
import sys
from pathlib import Path

from .discovery import read_name_status
from .ledger import (
    DEFAULT_LEDGER_RELATIVE_PATH,
    LEGACY_CPP_LEDGER_RELATIVE_PATH,
    LedgerError,
)
from .runner import run_validation
from .validators import build_validator_contexts, get_spec, registered_languages


REPO_ROOT = Path(__file__).resolve().parents[2]


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="validate_sources",
        description=(
            "Incrementally validate source files against a persistent, "
            "multi-language ledger. Only successful validations are recorded."
        ),
    )
    parser.add_argument(
        "--ledger",
        default=DEFAULT_LEDGER_RELATIVE_PATH,
        help="Ledger path relative to the repository root (default: %s)"
        % DEFAULT_LEDGER_RELATIVE_PATH,
    )
    parser.add_argument(
        "--changed-files",
        help="git diff --name-status file (text or NUL separated).",
    )
    parser.add_argument(
        "--force",
        action="store_true",
        help="Revalidate every eligible file, ignoring matching ledger records.",
    )
    parser.add_argument(
        "--path",
        dest="scan_paths",
        action="append",
        help="Restrict a full scan to this repository-relative directory (repeatable).",
    )
    parser.add_argument(
        "--language",
        action="append",
        help="Validate only this language (repeatable). Registered: %s"
        % ", ".join(registered_languages()),
    )
    parser.add_argument(
        "--repo-root",
        default=str(REPO_ROOT),
        help="Repository root (default: the checkout containing this script).",
    )
    parser.add_argument(
        "--json-report",
        help="Optional path for a metadata-only JSON report.",
    )
    return parser


def main(argv=None) -> int:
    args = build_parser().parse_args(argv)
    repo_root = Path(args.repo_root).resolve()

    ledger_path = Path(args.ledger)
    if not ledger_path.is_absolute():
        ledger_path = repo_root / ledger_path

    languages = args.language or None
    requested = list(languages) if languages else list(registered_languages())
    unknown = [language for language in requested if language not in registered_languages()]
    if unknown:
        print(
            "Unknown validator language(s): %s" % ", ".join(sorted(unknown)),
            file=sys.stderr,
        )
        return 2

    contexts = build_validator_contexts(repo_root, languages)

    extensions = None
    if languages:
        selected_extensions = set()
        for language in contexts:
            spec = get_spec(language)
            if spec is not None:
                selected_extensions.update(spec.extensions)
        extensions = sorted(selected_extensions)

    print("Incremental Source Validation")
    print("=" * 50)
    for language in sorted(contexts):
        context = contexts[language]
        if context.available:
            identity = (
                context.toolchain.get("compiler")
                or context.toolchain.get("interpreter")
                or language
            )
            print(
                "%-8s available: %s %s (profile %s)"
                % (
                    language,
                    identity,
                    context.toolchain.get("version", ""),
                    context.fingerprint[:16],
                )
            )
        else:
            print(
                "%-8s unavailable: %s"
                % (language, context.unavailable_reason or "unknown reason")
            )
    print("Ledger: %s" % ledger_path)

    if not any(context.available for context in contexts.values()):
        print("No validator is available in this environment.", file=sys.stderr)
        return 1

    changes = None
    if args.changed_files and not args.force:
        changes = read_name_status(Path(args.changed_files))

    print(
        "Mode: %s"
        % ("forced" if args.force else ("changed" if changes is not None else "full"))
    )
    print()

    try:
        report = run_validation(
            repo_root=repo_root,
            ledger_path=ledger_path,
            validators=contexts,
            changes=changes,
            scan_roots=args.scan_paths,
            force=args.force,
            manifest_dir=repo_root / "data" / "submissions",
            legacy_ledger_path=repo_root / LEGACY_CPP_LEDGER_RELATIVE_PATH,
            extensions=extensions,
        )
    except LedgerError as error:
        print("Error: %s" % error, file=sys.stderr)
        return 1

    for outcome in report.outcomes:
        detail = " (%s)" % outcome.detail if outcome.detail else ""
        print("[%s] %s%s" % (outcome.status, outcome.path, detail))

    print()
    print("=" * 50)
    print("VALIDATION SUMMARY")
    print("=" * 50)
    print("\n".join(report.summary_lines()))

    if args.json_report:
        report_path = Path(args.json_report)
        report_path.parent.mkdir(parents=True, exist_ok=True)
        report_path.write_text(
            json.dumps(report.to_dict(), indent=2) + "\n", encoding="utf-8"
        )

    if report.failed:
        print()
        print("Validation failed: %d file(s) did not validate" % report.failed)
        return 1
    if report.stale_manifest_references:
        print()
        print("Validation failed: stale submission manifest references")
        return 1

    if report.unsupported:
        print()
        print(
            "Validation completed with %d unsupported or environment-blocked file(s); "
            "these are not recorded as validated." % report.unsupported
        )
    else:
        print()
        print("All eligible files validated or already recorded.")

    return 0
