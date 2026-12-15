#!/usr/bin/env python3
"""
Local CLI for exporting accepted LeetCode submissions into the archive.

Reads ``LEETCODE_SESSION`` and optional ``LEETCODE_CSRF_TOKEN`` from
environment variables (or prompts interactively without echoing) and archives
accepted solutions under ``submissions/leetcode/<problem-slug>/<id>.<ext>``
with a manifest at ``data/submissions/leetcode.json``.

Cookies are kept in memory only and are never written to disk.
"""

import argparse
import getpass
import os
import sys
from pathlib import Path
from typing import Optional, Sequence

REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.import_submissions.leetcode import (  # noqa: E402
    LEETCODE_DEFAULT_PAGE_SIZE,
    LEETCODE_RATE_LIMIT_SECONDS,
    LeetCodeClient,
    LeetCodeError,
    LocalExportClient,
    run_leetcode_import,
)
from scripts.import_submissions.manifest import ManifestError  # noqa: E402


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description=(
            "Export accepted LeetCode submissions using your browser session "
            "cookies into submissions/leetcode/ and data/submissions/leetcode.json."
        )
    )
    parser.add_argument(
        "--handle",
        default="prathamkashyap",
        help="LeetCode username expected for the session (default: prathamkashyap).",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Fetch and validate in memory without writing files or manifest.",
    )
    parser.add_argument(
        "--max-pages",
        type=int,
        default=0,
        help="Maximum submission pages to fetch (0 means all pages; 20 items/page).",
    )
    parser.add_argument(
        "--page-size",
        type=int,
        default=LEETCODE_DEFAULT_PAGE_SIZE,
        help="Submissions per page (default: 20, LeetCode API max).",
    )
    parser.add_argument(
        "--full",
        action="store_true",
        help="Ignore incremental checkpoint and scan full submission history.",
    )
    parser.add_argument(
        "--rate-limit",
        type=float,
        default=LEETCODE_RATE_LIMIT_SECONDS,
        help="Minimum seconds between requests (default: 1.5).",
    )
    parser.add_argument(
        "--from-file",
        type=Path,
        default=None,
        help="Import from a browser-exported JSON file instead of live API cookies.",
    )
    return parser


def _clean_cookie_input(raw: str, env_name: str) -> str:
    value = raw.strip().strip('"').strip("'").strip()
    for prefix in (env_name + "=", env_name + ":"):
        if value.startswith(prefix):
            value = value[len(prefix):].strip().strip('"').strip("'").strip()
    return value


def _resolve_cookie(env_name: str, prompt: str, required: bool) -> str:
    value = _clean_cookie_input(os.environ.get(env_name, ""), env_name)
    if value:
        return value
    if sys.stdin.isatty():
        entered = _clean_cookie_input(getpass.getpass(prompt), env_name)
        if entered:
            return entered
    if required:
        raise ValueError(
            "Missing %s environment variable (or interactive input)." % env_name
        )
    return ""


def main(argv: Optional[Sequence[str]] = None) -> int:
    args = build_parser().parse_args(argv)
    try:
        if args.from_file is not None:
            client = LocalExportClient(
                handle=args.handle,
                export_path=args.from_file,
            )
        else:
            session_cookie = _resolve_cookie(
                "LEETCODE_SESSION",
                "LEETCODE_SESSION cookie (hidden): ",
                required=True,
            )
            csrf_token = _resolve_cookie(
                "LEETCODE_CSRF_TOKEN",
                "LEETCODE_CSRF_TOKEN (optional, hidden, Enter to skip): ",
                required=False,
            )
            client = LeetCodeClient(
                handle=args.handle,
                session_cookie=session_cookie,
                csrf_token=csrf_token or None,
                rate_limit_seconds=args.rate_limit,
            )
        report = run_leetcode_import(
            handle=args.handle,
            client=client,
            repo_root=REPO_ROOT,
            manifest_dir=REPO_ROOT / "data" / "submissions",
            dry_run=args.dry_run,
            max_pages=args.max_pages,
            page_size=args.page_size,
            full_rescan=args.full,
        )
    except (ValueError, LeetCodeError, ManifestError) as error:
        print("Error: %s" % error, file=sys.stderr)
        return 1

    print("LeetCode import (%s, dry_run=%s)" % (report.mode, report.dry_run))
    print("  Pages fetched:        %d" % report.pages_fetched)
    print("  Submissions seen:     %d" % report.submissions_seen)
    print("  Accepted:             %d" % report.accepted)
    print("  Rejected (skipped):   %d" % report.rejected)
    if args.dry_run:
        print("  Importable:           %d" % report.importable)
    else:
        print("  Imported:             %d" % report.imported)
    print("  Existing/duplicates:  %d" % (report.existing + report.duplicates))
    print("  Unsupported language: %d" % report.unsupported_language)
    print("  Missing source:       %d" % report.missing_source)
    print("  Collisions:           %d" % report.collisions)
    print("  Checkpoint:           %s -> %s" % (report.checkpoint_before, report.checkpoint_after))
    if report.errors:
        print("  Warnings/errors (%d):" % len(report.errors))
        for item in report.errors[:10]:
            print("    - %s" % item)
    return 0


if __name__ == "__main__":
    sys.exit(main())
