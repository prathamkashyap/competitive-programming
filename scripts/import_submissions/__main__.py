"""
Command line entry point for the cloud-only submission importer.

Run inside a GitHub-hosted Actions runner for real imports. The importer never
prints submission source code.
"""

import argparse
import json
import os
import sys
from pathlib import Path

from .changes import classify_changes, pr_body, pr_title, should_prepare_pr
from .codeforces import CODEFORCES_DEFAULT_PAGE_SIZE, CodeforcesClient, CodeforcesError
from .environment import LocalExecutionError, require_github_hosted_runner
from .importer import ImportValidationError, run_import
from .manifest import ManifestError, verify_manifests
from .platforms import capability_rows, get_capability


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="python3 -m scripts.import_submissions",
        description=(
            "Import accepted submissions from a competitive programming platform. "
            "Source code is retrieved only in the runner workspace and is never printed."
        ),
    )
    parser.add_argument("--platform", default="codeforces")
    parser.add_argument("--handle", default="prathamkashyap")
    parser.add_argument(
        "--max-pages",
        type=int,
        default=1,
        help="Maximum submission pages to read; 0 means no limit.",
    )
    parser.add_argument("--page-size", type=int, default=CODEFORCES_DEFAULT_PAGE_SIZE)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument(
        "--validate-sources",
        action="store_true",
        help=(
            "Validate imported sources with every available language validator "
            "before writing the manifest. Ignored during a dry run."
        ),
    )
    parser.add_argument(
        "--full",
        action="store_true",
        help="Ignore the incremental checkpoint and rescan history.",
    )
    parser.add_argument(
        "--retry-unresolved-after-days",
        type=int,
        default=7,
        help="Rescan history when unresolved submissions are older than this (default: 7).",
    )
    parser.add_argument(
        "--no-retry-unresolved",
        action="store_true",
        help="Never force a rescan for unresolved submissions.",
    )
    parser.add_argument(
        "--rescan-unresolved",
        action="store_true",
        help="Force a history rescan to retry unresolved submissions.",
    )
    parser.add_argument(
        "--full-rescan-after-days",
        type=int,
        default=30,
        help=(
            "Periodically rescan full history to recover never-encountered "
            "submissions (default: 30; 0 disables)."
        ),
    )
    parser.add_argument(
        "--no-periodic-rescan",
        action="store_true",
        help="Disable the periodic full-history rescan.",
    )
    parser.add_argument("--manifest-dir", type=Path, default=Path("data/submissions"))
    parser.add_argument("--repo-root", type=Path, default=Path("."))
    parser.add_argument("--report-json", type=Path)
    parser.add_argument(
        "--capabilities",
        action="store_true",
        help="Print the platform capability registry and exit.",
    )
    parser.add_argument(
        "--verify-manifest",
        action="store_true",
        help="Verify archived source hashes against submission manifests and exit.",
    )
    parser.add_argument(
        "--classify-changes",
        action="store_true",
        help=(
            "Read 'git status --porcelain' lines from stdin and print the "
            "import change classification as JSON."
        ),
    )
    return parser


def main(argv=None) -> int:
    args = build_parser().parse_args(argv)

    if args.capabilities:
        for row in capability_rows():
            print(
                "%-14s %-28s %s"
                % (row["platform"], row["report_label"], row["notes"])
            )
        return 0

    if args.classify_changes:
        paths = []
        for line in sys.stdin:
            line = line.rstrip("\n")
            if len(line) > 3:
                paths.append(line[3:].strip().strip('"'))
        kind = classify_changes(paths)
        print(
            json.dumps(
                {
                    "kind": kind,
                    "changed": should_prepare_pr(kind),
                    "title": pr_title(kind),
                    "body": pr_body(kind),
                }
            )
        )
        return 0

    if args.verify_manifest:
        verification = verify_manifests(args.manifest_dir, args.repo_root)
        print(
            "Manifests: %d, entries: %d, verified: %d"
            % (
                verification["manifests"],
                verification["entries"],
                verification["verified"],
            )
        )
        for label in ("missing_files", "hash_mismatches", "errors"):
            for problem in verification[label]:
                print("  %s: %s" % (label, problem))
        if (
            verification["missing_files"]
            or verification["hash_mismatches"]
            or verification["errors"]
        ):
            return 1
        return 0

    try:
        require_github_hosted_runner()
    except LocalExecutionError as error:
        print("Error: %s" % error, file=sys.stderr)
        return 2

    if args.max_pages < 0:
        print("--max-pages must be zero or positive", file=sys.stderr)
        return 2
    if args.page_size <= 0:
        print("--page-size must be positive", file=sys.stderr)
        return 2
    if args.retry_unresolved_after_days < 0:
        print("--retry-unresolved-after-days must be zero or positive", file=sys.stderr)
        return 2
    if args.full_rescan_after_days < 0:
        print("--full-rescan-after-days must be zero or positive", file=sys.stderr)
        return 2

    full_rescan_after_days = (
        0 if args.no_periodic_rescan else args.full_rescan_after_days
    )

    rescan_unresolved = None
    if args.no_retry_unresolved:
        rescan_unresolved = False
    elif args.rescan_unresolved:
        rescan_unresolved = True

    capability = get_capability(args.platform)
    if not capability.implemented:
        print(
            "Source import for %s is %s"
            % (capability.platform, capability.report_label),
            file=sys.stderr,
        )
        return 1

    api_key = os.environ.get("CODEFORCES_API_KEY")
    api_secret = os.environ.get("CODEFORCES_API_SECRET")
    if not api_key or not api_secret:
        print(
            "CODEFORCES_API_KEY and CODEFORCES_API_SECRET must be set; "
            "includeSources requires an authenticated request for your own account",
            file=sys.stderr,
        )
        return 2

    client = CodeforcesClient(args.handle, api_key=api_key, api_secret=api_secret)

    source_validator = None
    if args.validate_sources and not args.dry_run:
        from scripts.validation.cpp import cleanup_validation_output
        from scripts.validation.ledger import (
            DEFAULT_LEDGER_RELATIVE_PATH,
            LEGACY_CPP_LEDGER_RELATIVE_PATH,
            LedgerError,
        )
        from scripts.validation.runner import run_validation
        from scripts.validation.validators import build_validator_contexts

        contexts = build_validator_contexts(Path(args.repo_root).resolve())

        def source_validator(repo_root, manifest_dir):
            try:
                return run_validation(
                    repo_root=repo_root,
                    ledger_path=Path(repo_root) / DEFAULT_LEDGER_RELATIVE_PATH,
                    validators=contexts,
                    scan_roots=["submissions"],
                    manifest_dir=manifest_dir,
                    legacy_ledger_path=Path(repo_root)
                    / LEGACY_CPP_LEDGER_RELATIVE_PATH,
                )
            except LedgerError as error:
                raise ImportValidationError(str(error)) from None
            finally:
                cleanup_validation_output(repo_root)

    try:
        report = run_import(
            platform=args.platform,
            handle=args.handle,
            client=client,
            repo_root=args.repo_root,
            manifest_dir=args.manifest_dir,
            dry_run=args.dry_run,
            max_pages=args.max_pages,
            page_size=args.page_size,
            full_rescan=args.full,
            validate_fn=source_validator,
            retry_unresolved_after_days=args.retry_unresolved_after_days,
            rescan_unresolved=rescan_unresolved,
            full_rescan_after_days=full_rescan_after_days,
        )
    except (CodeforcesError, ImportValidationError, ManifestError, ValueError) as error:
        print("Import failed: %s" % error, file=sys.stderr)
        return 1

    print("\n".join(report.summary_lines()))

    if args.report_json:
        args.report_json.parent.mkdir(parents=True, exist_ok=True)
        args.report_json.write_text(
            json.dumps(report.to_dict(), indent=2) + "\n", encoding="utf-8"
        )

    return 0


if __name__ == "__main__":
    sys.exit(main())
