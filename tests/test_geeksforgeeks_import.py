"""
Synthetic unit tests for the GeeksforGeeks browser-export submission importer.
"""

import json
import tempfile
import unittest
from datetime import datetime, timezone
from pathlib import Path

from scripts.import_submissions.geeksforgeeks import (
    GeeksforGeeksExportClient,
    GeeksforGeeksExportError,
    run_geeksforgeeks_import,
)
from scripts.import_submissions.manifest import load_manifest, verify_manifests

NOW = datetime(2026, 12, 15, 14, 0, tzinfo=timezone.utc)


def _sample_export(items, handle="prathamkashyap"):
    return {"handle": handle, "submissions": items}


class TestGeeksforGeeksImport(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def _write_export(self, payload, name="gfg-submissions.json"):
        path = self.root / name
        path.write_text(json.dumps(payload), encoding="utf-8")
        return path

    def test_dry_run_import_and_idempotency(self):
        export_path = self._write_export(
            _sample_export(
                [
                    {
                        "submission_id": 9001,
                        "status": "Correct",
                        "language": "cpp",
                        "problem_slug": "kadanes-algorithm",
                        "problem_name": "Kadane's Algorithm",
                        "code": "class Solution { public: int maxSubarraySum(int a[]) { return 0; } };\n",
                    },
                    {
                        "submission_id": 9000,
                        "status": "Wrong Answer",
                        "language": "python3",
                        "problem_slug": "kadanes-algorithm",
                        "code": "print(0)\n",
                    },
                    {
                        "submission_id": 8999,
                        "status": "Accepted",
                        "language": "java",
                        "problem_slug": "missing-number-in-array",
                        "code": "class Solution { int missingNumber(int n, int arr[]) { return 0; } }\n",
                    },
                ]
            )
        )

        client = GeeksforGeeksExportClient(handle="prathamkashyap", export_path=export_path)
        dry = run_geeksforgeeks_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=True,
            now=NOW,
        )
        self.assertEqual(dry.accepted, 2)
        self.assertEqual(dry.rejected, 1)
        self.assertEqual(dry.importable, 2)
        self.assertFalse((self.root / "submissions").exists())

        first = run_geeksforgeeks_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(first.imported, 2)
        self.assertEqual(first.checkpoint_after, 9001)
        self.assertTrue(
            (self.root / "submissions/geeksforgeeks/kadanes-algorithm/9001.cpp").is_file()
        )
        self.assertTrue(
            (self.root / "submissions/geeksforgeeks/missing-number-in-array/8999.java").is_file()
        )

        second = run_geeksforgeeks_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(second.imported, 0)
        self.assertEqual(second.existing, 2)

        manifest = load_manifest(self.manifest_dir / "geeksforgeeks.json", "geeksforgeeks")
        self.assertEqual(len(manifest["submissions"]), 2)

        verified = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(verified["verified"], 2)
        self.assertEqual(verified["errors"], [])

    def test_handle_mismatch_is_rejected(self):
        export_path = self._write_export(_sample_export([], handle="someone_else"))
        client = GeeksforGeeksExportClient(handle="prathamkashyap", export_path=export_path)
        with self.assertRaises(GeeksforGeeksExportError):
            client.verify_handle()


if __name__ == "__main__":
    unittest.main()
