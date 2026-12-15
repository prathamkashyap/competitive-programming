"""
Synthetic unit tests for the HackerRank browser-export submission importer.
"""

import gzip
import json
import tempfile
import unittest
from datetime import datetime, timezone
from pathlib import Path

from scripts.import_submissions.hackerrank import (
    HackerRankExportClient,
    HackerRankExportError,
    run_hackerrank_import,
)
from scripts.import_submissions.languages import extension_for_language
from scripts.import_submissions.manifest import load_manifest, verify_manifests

NOW = datetime(2026, 12, 15, 11, 0, tzinfo=timezone.utc)


def _sample_export(items, handle="prathamkashyap"):
    return {"handle": handle, "submissions": items}


class TestHackerRankImport(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def _write_export(self, payload, name="hackerrank-submissions.json"):
        path = self.root / name
        path.write_text(json.dumps(payload), encoding="utf-8")
        return path

    def test_cpp_variants_map_to_cpp(self):
        self.assertEqual(extension_for_language("cpp14"), ".cpp")
        self.assertEqual(extension_for_language("cpp20"), ".cpp")
        self.assertEqual(extension_for_language("python3"), ".py")
        self.assertEqual(extension_for_language("java8"), ".java")

    def test_dry_run_and_import_with_manifest_verification(self):
        export_path = self._write_export(
            _sample_export(
                [
                    {
                        "id": 3001,
                        "status": "Accepted",
                        "language": "cpp20",
                        "created_at": 1734000000,
                        "challenge": {"slug": "solve-me-first", "name": "Solve Me First"},
                        "code": "#include <iostream>\nint main() { return 0; }\n",
                    },
                    {
                        "id": 3000,
                        "status": "Wrong Answer",
                        "language": "python3",
                        "created_at": 1733999000,
                        "challenge": {"slug": "solve-me-first", "name": "Solve Me First"},
                        "code": "print(0)\n",
                    },
                    {
                        "id": 2999,
                        "status": "Accepted",
                        "language": "python3",
                        "created_at": 1733998000,
                        "challenge_slug": "simple-array-sum",
                        "code": "print(sum(map(int, input().split())))\n",
                    },
                ]
            )
        )

        client = HackerRankExportClient(handle="prathamkashyap", export_path=export_path)
        dry = run_hackerrank_import(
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

        report = run_hackerrank_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(report.imported, 2)
        self.assertEqual(report.checkpoint_after, 3001)
        self.assertTrue(
            (self.root / "submissions/hackerrank/solve-me-first/3001.cpp").is_file()
        )
        self.assertTrue(
            (self.root / "submissions/hackerrank/simple-array-sum/2999.py").is_file()
        )

        manifest = load_manifest(self.manifest_dir / "hackerrank.json", "hackerrank")
        self.assertEqual(len(manifest["submissions"]), 2)

        verified = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(verified["verified"], 2)
        self.assertEqual(verified["errors"], [])

    def test_handle_mismatch_is_rejected(self):
        export_path = self._write_export(_sample_export([], handle="someone_else"))
        client = HackerRankExportClient(handle="prathamkashyap", export_path=export_path)
        with self.assertRaises(HackerRankExportError):
            client.verify_handle()


    def test_official_gzipped_account_archive_import_and_idempotency(self):
        gz_path = self.root / "prathamkashyap_data.json.gz"
        payload = {
            "username": "prathamkashyap",
            "submissions": [
                {
                    "contest": "Master",
                    "challenge": 'Say "Hello, World!" With Python',
                    "code": 'print("Hello, World!")\n',
                    "score": 1.0,
                    "language": "python3",
                },
                {
                    "contest": "Master",
                    "challenge": 'Say "Hello, World!" With Python',
                    "code": 'print("Hello, World!")\n',
                    "score": 1.0,
                    "language": "python3",
                },
                {
                    "contest": "Master",
                    "challenge": "Solve Me First",
                    "code": "SELECT 1;\n",
                    "score": 0.5,
                    "language": "mysql",
                },
            ],
        }
        with gzip.open(gz_path, "wt", encoding="utf-8") as handle:
            json.dump(payload, handle)

        client = HackerRankExportClient(handle="prathamkashyap", export_path=gz_path)
        first = run_hackerrank_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(first.accepted, 2)
        self.assertEqual(first.rejected, 1)
        self.assertEqual(first.imported, 1)
        self.assertEqual(first.duplicates, 1)

        second = run_hackerrank_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(second.imported, 0)
        self.assertEqual(second.existing, 2)

        verified = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(verified["verified"], 1)
        self.assertEqual(verified["errors"], [])


if __name__ == "__main__":
    unittest.main()
