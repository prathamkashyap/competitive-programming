"""
Synthetic unit tests for the CodeChef browser-export submission importer.
"""

import json
import tempfile
import unittest
from datetime import datetime, timezone
from pathlib import Path

from scripts.import_submissions.codechef import (
    CodeChefExportClient,
    CodeChefExportError,
    run_codechef_import,
)
from scripts.import_submissions.languages import extension_for_language
from scripts.import_submissions.manifest import load_manifest, verify_manifests

NOW = datetime(2026, 12, 15, 16, 0, tzinfo=timezone.utc)


def _sample_export(items, handle="prathamkashyap"):
    return {"handle": handle, "submissions": items}


class TestCodeChefImport(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def _write_export(self, payload, name="codechef-submissions.json"):
        path = self.root / name
        path.write_text(json.dumps(payload), encoding="utf-8")
        return path

    def test_codechef_languages_map_cleanly(self):
        self.assertEqual(extension_for_language("C++17"), ".cpp")
        self.assertEqual(extension_for_language("C++ 20"), ".cpp")
        self.assertEqual(extension_for_language("PYTH 3"), ".py")
        self.assertEqual(extension_for_language("JAVA"), ".java")

    def test_dry_run_import_and_idempotency(self):
        export_path = self._write_export(
            _sample_export(
                [
                    {
                        "id": 11002233,
                        "result": "AC",
                        "language": "C++17",
                        "problemCode": "FLOW001",
                        "code": "#include <iostream>\nint main() { return 0; }\n",
                    },
                    {
                        "id": 11002200,
                        "result": "WA",
                        "language": "PYTH 3",
                        "problemCode": "FLOW001",
                        "code": "print(0)\n",
                    },
                    {
                        "id": 11002100,
                        "result": "AC",
                        "language": "PYTH 3",
                        "problemCode": "TEST",
                        "code": "print(42)\n",
                    },
                ]
            )
        )

        client = CodeChefExportClient(handle="prathamkashyap", export_path=export_path)
        dry = run_codechef_import(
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

        first = run_codechef_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(first.imported, 2)
        self.assertEqual(first.checkpoint_after, 11002233)
        self.assertTrue((self.root / "submissions/codechef/FLOW001/11002233.cpp").is_file())
        self.assertTrue((self.root / "submissions/codechef/TEST/11002100.py").is_file())

        second = run_codechef_import(
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            now=NOW,
        )
        self.assertEqual(second.imported, 0)
        self.assertEqual(second.existing, 2)

        manifest = load_manifest(self.manifest_dir / "codechef.json", "codechef")
        self.assertEqual(len(manifest["submissions"]), 2)

        verified = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(verified["verified"], 2)
        self.assertEqual(verified["errors"], [])

    def test_handle_mismatch_is_rejected(self):
        export_path = self._write_export(_sample_export([], handle="someone_else"))
        client = CodeChefExportClient(handle="prathamkashyap", export_path=export_path)
        with self.assertRaises(CodeChefExportError):
            client.verify_handle()


if __name__ == "__main__":
    unittest.main()
