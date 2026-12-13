#!/usr/bin/env python3
"""
Merge or reconcile validation ledger documents.

Merge mode resolves a concurrent-update conflict during a workflow rebase.
When a base document is supplied, a three-way merge is used so that deletions
are respected. Records present on either side are kept; for the same path the
greatest (validated_at, sha256, profile) tuple wins.

Reconcile mode drops records that no longer match the checked-out source tree
(missing files, changed content, symlink escapes, or changed path identity).

Neither mode prints source text.
"""

import argparse
import json
import os
import sys
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from scripts.validation.ledger import (  # noqa: E402
    LedgerError,
    merge_ledger_documents,
    merge_ledger_documents_3way,
    normalize_ledger_document,
    reconcile_ledger_records,
)


def _read_document(path):
    if not path:
        return {"schema_version": 2, "records": {}}
    candidate = Path(path)
    if not candidate.exists() or candidate.stat().st_size == 0:
        return {"schema_version": 2, "records": {}}
    with open(candidate, "r", encoding="utf-8") as handle:
        return json.load(handle)


def _write_document(document, path):
    output = Path(path)
    output.parent.mkdir(parents=True, exist_ok=True)
    payload = json.dumps(document, indent=2, sort_keys=True) + "\n"
    fd, temporary = tempfile.mkstemp(prefix=".merged-ledger-", dir=str(output.parent))
    try:
        with os.fdopen(fd, "w", encoding="utf-8") as handle:
            handle.write(payload)
        os.replace(temporary, output)
    except Exception:
        try:
            os.unlink(temporary)
        except OSError:
            pass
        raise


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", help="Common-ancestor ledger document")
    parser.add_argument("--ours", help="Ledger document from the new base")
    parser.add_argument("--theirs", help="Ledger document from the replayed commit")
    parser.add_argument("--ledger", help="Ledger document to reconcile")
    parser.add_argument(
        "--reconcile",
        action="store_true",
        help="Reconcile an existing ledger against the repository tree.",
    )
    parser.add_argument(
        "--repo-root",
        help="Repository root used to verify records against actual files.",
    )
    parser.add_argument(
        "--path",
        dest="scope_paths",
        action="append",
        help="Restrict reconciliation to this repository-relative directory (repeatable).",
    )
    parser.add_argument(
        "--no-content-check",
        action="store_true",
        help="During reconciliation, verify existence and identity but not content hashes.",
    )
    parser.add_argument("--output", required=True, help="Output ledger path")
    args = parser.parse_args(argv)

    try:
        if args.reconcile:
            if not args.repo_root:
                print(
                    "Error: --reconcile requires --repo-root", file=sys.stderr
                )
                return 2
            records = normalize_ledger_document(
                _read_document(args.ledger or args.ours), "<reconcile>"
            )
            records, removed = reconcile_ledger_records(
                records,
                args.repo_root,
                roots=args.scope_paths,
                verify_content=not args.no_content_check,
            )
            document = {"schema_version": 2, "records": records}
            print(
                "Reconciled ledger: %d kept, %d removed."
                % (len(records), len(removed))
            )
        else:
            ours = _read_document(args.ours)
            theirs = _read_document(args.theirs)
            if args.base:
                document = merge_ledger_documents_3way(
                    _read_document(args.base), ours, theirs
                )
            else:
                document = merge_ledger_documents(ours, theirs)

            if args.repo_root:
                records, removed = reconcile_ledger_records(
                    document["records"],
                    args.repo_root,
                    roots=args.scope_paths,
                    verify_content=not args.no_content_check,
                )
                document = {"schema_version": 2, "records": records}
                print(
                    "Reconciled merged ledger: %d kept, %d removed."
                    % (len(records), len(removed))
                )
            else:
                print("Merged ledger with %d record(s)." % len(document["records"]))

        _write_document(document, args.output)
    except (LedgerError, OSError, ValueError) as error:
        print("Error: %s" % error, file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
