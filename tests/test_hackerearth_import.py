"""
Synthetic unit tests for the HackerEarth browser-export submission importer.
"""

import json
import tempfile
import unittest
from datetime import datetime, timezone
from pathlib import Path

from scripts.import_submissions.hackerearth import (
    HackerEarthExportClient,
    HackerEarthExportError,
    run_hackerearth_import,
)
from scripts.import_submissions.manifest import load_manifest, verify_manifests

NOW = datetime(2026, 12, 15, 17, 30, tzinfo=timezone.utc)


def _sample_export(items, handle="prathamkashyap"):
    return {"handle": handle, "submissions": items}


class TestHackerEarthImport(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def _write_export(self, payload, name="hackerearth-submissions.json"):
        path = self.root / name
        path.write_text(json.dumps(payload), encoding="utf-8")
        return path

    def test_dry_run_import_and_idempotency(self):
        export_path = self._write_export(
            _sample_export(
                [
                    {
                        "id": 77001,
                        "status": "AC",
                        "language": "C++17",
                        "problem_slug": "roy-and-profile-picture",
                        "problem_title": "Roy and Profile Picture",
                        "code": "#include <iostream>\nint main() { return 0; }\n",
                    },
                    {
                        "id": 77000,
                        "status": "WA",
                        "language": "Python 3",
                        "problem_slug": "roy-and-profile-picture",
                        "code": "print(0)\n",
                    },
                    {
                        "id": 76999,
                        "status": "Accepted",
                        "language": "Python 3",
                        "problem_title": "Toggle String",
                        "code": "print(input().swapcase())\n",
                    },
                ]
            )
        )

        client = HackerEarthExportClient(handle="prathamkashyap", export_path=export_path)
        dry = run_hackerearth_import(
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

        first = run_hackerearth_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(first.imported, 2)
        self.assertEqual(first.checkpoint_after, 77001)
        self.assertTrue(
            (self.root / "submissions/hackerearth/roy-and-profile-picture/77001.cpp").is_file()
        )
        self.assertTrue(
            (self.root / "submissions/hackerearth/toggle-string/76999.py").is_file()
        )

        second = run_hackerearth_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(second.imported, 0)
        self.assertEqual(second.existing, 2)

        manifest = load_manifest(self.manifest_dir / "hackerearth.json", "hackerearth")
        self.assertEqual(len(manifest["submissions"]), 2)

        verified = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(verified["verified"], 2)
        self.assertEqual(verified["errors"], [])

    def test_handle_mismatch_is_rejected(self):
        export_path = self._write_export(_sample_export([], handle="someone_else"))
        client = HackerEarthExportClient(handle="prathamkashyap", export_path=export_path)
        with self.assertRaises(HackerEarthExportError):
            client.verify_handle()


if __name__ == "__main__":
    unittest.main()
