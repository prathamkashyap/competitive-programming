"""
Import accepted GeeksforGeeks submissions from a browser-exported JSON file.

Usage::

    python3 scripts/import_geeksforgeeks.py --from-file ~/Downloads/gfg-submissions.json --dry-run
    python3 scripts/import_geeksforgeeks.py --from-file ~/Downloads/gfg-submissions.json
"""

import argparse
import sys
from pathlib import Path
from typing import List, Optional

REPO_ROOT = Path(__file__).resolve().parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.import_submissions.geeksforgeeks import (  # noqa: E402
    GFG_DEFAULT_PAGE_SIZE,
    GeeksforGeeksError,
    GeeksforGeeksExportClient,
    run_geeksforgeeks_import,
)
from scripts.import_submissions.manifest import ManifestError  # noqa: E402

DEFAULT_HANDLE = "prathamkashyap"


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description=(
            "Import accepted GeeksforGeeks submissions from a browser-exported "
            "JSON file into submissions/geeksforgeeks/ and data/submissions/geeksforgeeks.json."
        )
    )
    parser.add_argument(
        "--from-file",
        required=True,
        help="Path to the browser-exported gfg-submissions.json (or .json.gz) file.",
    )
    parser.add_argument(
        "--handle",
        default=DEFAULT_HANDLE,
        help=f"GeeksforGeeks username expected for the export (default: {DEFAULT_HANDLE}).",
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
        default=GFG_DEFAULT_PAGE_SIZE,
        help=f"Submissions per page (default: {GFG_DEFAULT_PAGE_SIZE}).",
    )
    parser.add_argument(
        "--full",
        action="store_true",
        help="Ignore incremental checkpoint and scan full export.",
    )
    return parser


def main(argv: Optional[List[str]] = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)

    try:
        client = GeeksforGeeksExportClient(
            handle=args.handle,
            export_path=Path(args.from_file),
        )
        report = run_geeksforgeeks_import(
            handle=args.handle,
            client=client,
            repo_root=REPO_ROOT,
            manifest_dir=REPO_ROOT / "data" / "submissions",
            dry_run=args.dry_run,
            max_pages=args.max_pages,
            page_size=args.page_size,
            full_rescan=args.full,
        )
    except (GeeksforGeeksError, ManifestError, ValueError) as error:
        print("GeeksforGeeks import error: %s" % error, file=sys.stderr)
        return 1

    print("GeeksforGeeks import (%s, dry_run=%s)" % (report.mode, report.dry_run))
    print("  Pages fetched:        %d" % report.pages_fetched)
    print("  Submissions seen:     %d" % report.submissions_seen)
    print("  Accepted:             %d" % report.accepted)
    print("  Rejected (skipped):   %d" % report.rejected)
    if report.dry_run:
        print("  Importable:           %d" % report.importable)
    else:
        print("  Imported:             %d" % report.imported)
    print("  Existing/duplicates:  %d" % (report.existing + report.duplicates))
    print("  Unsupported language: %d" % report.unsupported_language)
    print("  Missing source:       %d" % report.missing_source)
    print("  Collisions:           %d" % report.collisions)
    print(
        "  Checkpoint:           %s -> %s"
        % (report.checkpoint_before, report.checkpoint_after)
    )
    if report.errors:
        print("  Errors (%d):" % len(report.errors), file=sys.stderr)
        for item in report.errors[:10]:
            print("    - %s" % item, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
