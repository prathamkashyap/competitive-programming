#!/usr/bin/env python3
"""
Local CLI for importing accepted HackerRank submissions from a browser-exported
JSON file into ``submissions/hackerrank/<challenge-slug>/<id>.<ext>`` with a
manifest at ``data/submissions/hackerrank.json``.
"""

import argparse
import sys
from pathlib import Path
from typing import Optional, Sequence

REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.import_submissions.hackerrank import (  # noqa: E402
    HACKERRANK_DEFAULT_PAGE_SIZE,
    HackerRankError,
    HackerRankExportClient,
    run_hackerrank_import,
)
from scripts.import_submissions.manifest import ManifestError  # noqa: E402


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description=(
            "Import accepted HackerRank submissions from a browser-exported JSON "
            "file into submissions/hackerrank/ and data/submissions/hackerrank.json."
        )
    )
    parser.add_argument(
        "--from-file",
        type=Path,
        required=True,
        help="Path to the browser-exported hackerrank-submissions.json file.",
    )
    parser.add_argument(
        "--handle",
        default="prathamkashyap",
        help="HackerRank username expected for the export (default: prathamkashyap).",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Validate in memory without writing files or manifest.",
    )
    parser.add_argument(
        "--max-pages",
        type=int,
        default=0,
        help="Maximum submission pages to process (0 means all pages).",
    )
    parser.add_argument(
        "--page-size",
        type=int,
        default=HACKERRANK_DEFAULT_PAGE_SIZE,
        help="Submissions per page (default: 100).",
    )
    parser.add_argument(
        "--full",
        action="store_true",
        help="Ignore incremental checkpoint and scan full export.",
    )
    return parser


def main(argv: Optional[Sequence[str]] = None) -> int:
    args = build_parser().parse_args(argv)
    try:
        client = HackerRankExportClient(
            handle=args.handle,
            export_path=args.from_file,
        )
        report = run_hackerrank_import(
            handle=args.handle,
            client=client,
            repo_root=REPO_ROOT,
            manifest_dir=REPO_ROOT / "data" / "submissions",
            dry_run=args.dry_run,
            max_pages=args.max_pages,
            page_size=args.page_size,
            full_rescan=args.full,
        )
    except (ValueError, HackerRankError, ManifestError) as error:
        print("Error: %s" % error, file=sys.stderr)
        return 1

    print("HackerRank import (%s, dry_run=%s)" % (report.mode, report.dry_run))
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
