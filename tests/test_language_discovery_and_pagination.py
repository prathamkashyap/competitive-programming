"""
Cross-component language discovery and pagination reliability tests.

All API responses are synthetic and no network access occurs.
"""

import json
import re
import tempfile
import unittest
from datetime import datetime, timedelta, timezone
from pathlib import Path

from scripts.import_submissions.changes import (
    CHANGE_METADATA,
    CHANGE_NONE,
    CHANGE_SOURCE,
    classify_changes,
    guard_matches_title,
    pr_body,
    pr_title,
    should_prepare_pr,
)
from scripts.import_submissions.importer import run_import
from scripts.import_submissions.manifest import (
    load_manifest,
    periodic_rescan_due,
    unresolved_due_ids,
)
from scripts.validation.discovery import (
    EXTENSION_LANGUAGES,
    derive_target_metadata,
    iter_source_files,
)
from scripts.validation.models import CompileResult
from scripts.validation.profile import build_profile
from scripts.validation.runner import run_validation
from scripts.validation.validators import ValidatorContext

NOW = datetime(2026, 4, 5, 6, 7, 8, tzinfo=timezone.utc)


def raw(submission_id, source="int main() { return 0; }\n", language="GNU C++17"):
    return {
        "id": submission_id,
        "verdict": "OK",
        "creationTimeSeconds": 1704100000,
        "programmingLanguage": language,
        "problem": {"contestId": 1701, "index": "A", "name": "Synthetic"},
        "source": source,
    }


class MutableClient:
    """Offset-based API simulation over a mutable newest-first listing."""

    def __init__(self, listing, mutations=None, fail_on_fetch=None):
        self.listing = list(listing)
        self.mutations = mutations or {}
        self.fail_on_fetch = fail_on_fetch
        self.fetches = 0

    def verify_handle(self):
        return "prathamkashyap"

    def fetch_status_page(self, from_index, count=100, include_sources=True):
        self.fetches += 1
        page = self.listing[from_index:from_index + count]
        mutation = self.mutations.get(self.fetches)
        if mutation is not None:
            mutation(self.listing)
        if self.fail_on_fetch == self.fetches:
            raise RuntimeError("synthetic interruption")
        return page


def make_context(language):
    return ValidatorContext(
        language=language,
        profile=build_profile(
            validator_version="1.0",
            compiler=language,
            compiler_version="1.0",
            standard="default",
            flags=[],
            implementation_sha256="impl-" + language,
            os_name="linux",
            machine="x86_64",
            language_rules={"language": language},
            language=language,
        ),
        toolchain={
            "compiler": language,
            "version": "1.0",
            "standard": "default",
            "flags": [],
        },
        validator_version="1.0",
        validate_fn=lambda path: CompileResult(success=True),
    )


class PaginationTestCase(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.manifest_dir = self.root / "data/submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def import_run(self, client, now=NOW, max_pages=0, page_size=2, dry_run=False, **kwargs):
        return run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=dry_run,
            max_pages=max_pages,
            page_size=page_size,
            now=now,
            **kwargs,
        )

    def manifest(self):
        return load_manifest(self.manifest_dir / "codeforces.json", "codeforces")

    def archived_ids(self):
        return {
            str(entry["submission_id"])
            for entry in self.manifest().get("submissions", [])
        }


class TestPagination(PaginationTestCase):
    def test_full_stable_result_set(self):
        report = self.import_run(MutableClient([raw(3), raw(2), raw(1)]))
        self.assertEqual(self.archived_ids(), {"1", "2", "3"})
        self.assertEqual(report.duplicates, 0)
        self.assertTrue(self.manifest()["sync"]["history_complete"])
        self.assertEqual(self.manifest()["sync"]["last_full_scan"], NOW.isoformat())

    def test_single_prepend_between_requests_causes_overlap_not_gap(self):
        def prepend(listing):
            listing[0:0] = [raw(5), raw(4)]

        report = self.import_run(
            MutableClient([raw(3), raw(2), raw(1)], mutations={1: prepend})
        )
        self.assertTrue({"1", "2", "3"} <= self.archived_ids())
        self.assertGreaterEqual(report.duplicates, 2)

    def test_multiple_prepends_between_requests(self):
        next_id = [100]

        def prepend(listing):
            batch = []
            for _ in range(3):
                batch.append(raw(next_id[0]))
                next_id[0] += 1
            listing[0:0] = batch

        client = MutableClient(
            [raw(6), raw(5), raw(4), raw(3), raw(2), raw(1)],
            mutations={1: prepend, 2: prepend},
        )
        self.import_run(client)
        self.assertTrue({"1", "2", "3", "4", "5", "6"} <= self.archived_ids())

    def test_duplicate_ids_across_pages_are_imported_once(self):
        client = MutableClient([raw(2), raw(1), raw(2), raw(1), raw(3)])
        report = self.import_run(client)
        self.assertEqual(self.archived_ids(), {"1", "2", "3"})
        self.assertEqual(report.duplicates, 2)
        files = list((self.root / "submissions").rglob("*.cpp"))
        self.assertEqual(len(files), 3)

    def test_front_removal_can_shift_offset_and_miss_a_record(self):
        def remove_front(listing):
            listing.pop(0)

        client = MutableClient(
            [raw(10), raw(9), raw(8), raw(7), raw(6)],
            mutations={1: remove_front},
        )
        self.import_run(client)
        archived = self.archived_ids()
        self.assertNotIn("8", archived)
        self.assertTrue({"10", "9", "7", "6"} <= archived)
        self.assertTrue(self.manifest()["sync"]["history_complete"])

    def test_periodic_rescan_recovers_a_previously_missed_submission(self):
        def remove_front(listing):
            listing.pop(0)

        listing = [raw(10), raw(9), raw(8), raw(7), raw(6)]
        self.import_run(MutableClient(listing, mutations={1: remove_front}))
        self.assertNotIn("8", self.archived_ids())

        later = NOW + timedelta(days=31)
        report = self.import_run(MutableClient(listing), now=later)

        self.assertTrue(report.periodic_rescan)
        self.assertEqual(report.mode, "full")
        self.assertIn("8", self.archived_ids())
        self.assertIn("10", self.archived_ids())
        self.assertEqual(
            self.manifest()["sync"]["last_full_scan"], later.isoformat()
        )

    def test_interrupted_full_scan_does_not_persist_checkpoint(self):
        client = MutableClient(
            [raw(4), raw(3), raw(2), raw(1)], fail_on_fetch=2
        )
        with self.assertRaises(RuntimeError):
            self.import_run(client)
        self.assertFalse((self.manifest_dir / "codeforces.json").exists())

    def test_bounded_scan_does_not_declare_complete_history(self):
        report = self.import_run(
            MutableClient([raw(4), raw(3), raw(2), raw(1)]), max_pages=1
        )
        manifest = self.manifest()
        self.assertFalse(manifest["sync"]["history_complete"])
        self.assertIsNone(manifest["sync"]["last_full_scan"])
        self.assertEqual(manifest["sync"]["highest_submission_id"], 4)
        self.assertFalse(report.reached_history_end)

    def test_incremental_scan_when_no_rescan_is_due(self):
        self.import_run(MutableClient([raw(6), raw(5), raw(4), raw(3), raw(2), raw(1)]))
        last_scan = self.manifest()["sync"]["last_full_scan"]

        report = self.import_run(
            MutableClient([raw(6), raw(5), raw(4), raw(3), raw(2), raw(1)]),
            now=NOW + timedelta(days=1),
        )

        self.assertEqual(report.mode, "incremental")
        self.assertFalse(report.periodic_rescan)
        self.assertFalse(report.rescan_unresolved)
        self.assertEqual(report.pages_fetched, 1)
        self.assertEqual(self.manifest()["sync"]["last_full_scan"], last_scan)

    def test_periodic_rescan_becomes_due_independently_of_unresolved(self):
        self.import_run(MutableClient([raw(3), raw(2), raw(1)]))
        self.assertEqual(self.manifest().get("unresolved"), {})

        report = self.import_run(
            MutableClient([raw(3), raw(2), raw(1)]),
            now=NOW + timedelta(days=31),
        )

        self.assertTrue(report.periodic_rescan)
        self.assertFalse(report.rescan_unresolved)
        self.assertEqual(report.mode, "full")

    def test_periodic_rescan_can_be_disabled(self):
        self.import_run(MutableClient([raw(3), raw(2), raw(1)]))
        report = self.import_run(
            MutableClient([raw(3), raw(2), raw(1)]),
            now=NOW + timedelta(days=31),
            full_rescan_after_days=0,
        )
        self.assertFalse(report.periodic_rescan)
        self.assertEqual(report.mode, "incremental")


class TestLanguageDiscovery(unittest.TestCase):
    def test_every_importer_extension_is_recognized_by_discovery(self):
        repo_root = Path(__file__).resolve().parent.parent
        text = (repo_root / "scripts/import_submissions/languages.py").read_text(
            encoding="utf-8"
        )
        emitted = set(re.findall(r'return "(\.[A-Za-z0-9]+)"', text))
        self.assertTrue(emitted, "no importer extensions were detected")
        self.assertEqual(
            emitted - set(EXTENSION_LANGUAGES),
            set(),
            "importer can emit extensions unknown to validation discovery",
        )

    def test_javascript_extension_is_mapped(self):
        self.assertEqual(EXTENSION_LANGUAGES.get(".js"), "javascript")
        self.assertEqual(
            derive_target_metadata("submissions/codeforces/1A/1.js")["language"],
            "javascript",
        )


class TestJavaScriptArchive(PaginationTestCase):
    def test_javascript_is_archived_discovered_and_reported_unsupported(self):
        report = self.import_run(
            MutableClient([raw(1, source="console.log(1);\n", language="JavaScript")])
        )
        self.assertEqual(report.imported, 1)

        archived = self.root / "submissions/codeforces/1701A/1.js"
        self.assertTrue(archived.exists())
        discovered = {
            path.resolve()
            for path in iter_source_files(self.root, roots=["submissions"])
        }
        self.assertIn(archived.resolve(), discovered)

        manifest_before = (self.manifest_dir / "codeforces.json").read_bytes()
        validation = run_validation(
            repo_root=self.root,
            ledger_path=self.root / "data/validation/ledger.json",
            validators={"cpp": make_context("cpp")},
            scan_roots=["submissions"],
            now=NOW,
            manifest_dir=self.manifest_dir,
        )

        self.assertEqual(validation.unsupported_languages, {"javascript": 1})
        self.assertEqual(validation.validated, 0)
        self.assertFalse((self.root / "data/validation/ledger.json").exists())
        self.assertEqual(
            (self.manifest_dir / "codeforces.json").read_bytes(), manifest_before
        )
        self.assertTrue(archived.exists())



class TestPeriodicRescanPersistence(PaginationTestCase):
    def test_noop_periodic_scan_saves_completion_timestamp(self):
        listing = [raw(2), raw(1)]
        self.import_run(MutableClient(listing))

        later = NOW + timedelta(days=31)
        report = self.import_run(MutableClient(listing), now=later)

        self.assertTrue(report.periodic_rescan)
        self.assertTrue(report.full_history_completed)
        self.assertTrue(report.timestamp_update_prepared)
        self.assertTrue(report.timestamp_persisted)
        self.assertEqual(report.imported, 0)
        self.assertEqual(
            self.manifest()["sync"]["last_full_scan"], later.isoformat()
        )

    def test_second_run_respects_saved_cadence(self):
        listing = [raw(2), raw(1)]
        self.import_run(MutableClient(listing))
        self.import_run(MutableClient(listing), now=NOW + timedelta(days=31))

        report = self.import_run(
            MutableClient(listing), now=NOW + timedelta(days=32)
        )

        self.assertFalse(report.periodic_rescan)
        self.assertEqual(report.mode, "incremental")
        self.assertEqual(report.pages_fetched, 1)

    def test_bounded_scan_does_not_update_timestamp(self):
        listing = [raw(4), raw(3), raw(2), raw(1)]
        self.import_run(MutableClient(listing))
        before = self.manifest()["sync"]["last_full_scan"]

        report = self.import_run(
            MutableClient(listing), now=NOW + timedelta(days=31), max_pages=1
        )

        self.assertTrue(report.periodic_rescan)
        self.assertFalse(report.full_history_completed)
        self.assertFalse(report.timestamp_update_prepared)
        self.assertFalse(report.timestamp_persisted)
        self.assertEqual(self.manifest()["sync"]["last_full_scan"], before)

    def test_interrupted_scan_does_not_update_timestamp(self):
        listing = [raw(4), raw(3), raw(2), raw(1)]
        self.import_run(MutableClient(listing))
        before = self.manifest()["sync"]["last_full_scan"]

        with self.assertRaises(RuntimeError):
            self.import_run(
                MutableClient(listing, fail_on_fetch=2),
                now=NOW + timedelta(days=31),
            )

        self.assertEqual(self.manifest()["sync"]["last_full_scan"], before)

    def test_dry_run_prepares_but_does_not_persist_timestamp(self):
        listing = [raw(2), raw(1)]
        self.import_run(MutableClient(listing))
        manifest_path = self.manifest_dir / "codeforces.json"
        before = manifest_path.read_bytes()

        report = self.import_run(
            MutableClient(listing),
            now=NOW + timedelta(days=31),
            dry_run=True,
        )

        self.assertTrue(report.periodic_rescan)
        self.assertTrue(report.full_history_completed)
        self.assertTrue(report.timestamp_update_prepared)
        self.assertFalse(report.timestamp_persisted)
        self.assertEqual(manifest_path.read_bytes(), before)

    def test_future_and_malformed_timestamps_are_due(self):
        now = datetime(2026, 4, 5, tzinfo=timezone.utc)
        future = (now + timedelta(days=1000)).isoformat()

        self.assertTrue(
            periodic_rescan_due(
                {"sync": {"history_complete": True, "last_full_scan": future}},
                now,
                30,
            )
        )
        self.assertTrue(
            periodic_rescan_due(
                {"sync": {"history_complete": True, "last_full_scan": "not-a-date"}},
                now,
                30,
            )
        )
        self.assertEqual(
            unresolved_due_ids({"1": {"last_attempt": future}}, now, 7), ["1"]
        )
        self.assertEqual(
            unresolved_due_ids({"1": {"last_attempt": "not-a-date"}}, now, 7), ["1"]
        )

    def test_normal_timestamps_keep_cadence(self):
        now = datetime(2026, 4, 5, tzinfo=timezone.utc)

        def manifest_ago(days):
            return {
                "sync": {
                    "history_complete": True,
                    "last_full_scan": (now - timedelta(days=days)).isoformat(),
                }
            }

        self.assertFalse(periodic_rescan_due(manifest_ago(29), now, 30))
        self.assertTrue(periodic_rescan_due(manifest_ago(30), now, 30))
        self.assertFalse(
            unresolved_due_ids(
                {"1": {"last_attempt": (now - timedelta(days=6)).isoformat()}},
                now,
                7,
            )
        )
        self.assertEqual(
            unresolved_due_ids(
                {"1": {"last_attempt": (now - timedelta(days=7)).isoformat()}},
                now,
                7,
            ),
            ["1"],
        )


class TestImportChangeClassification(unittest.TestCase):
    def test_metadata_only_change(self):
        kind = classify_changes(["data/submissions/codeforces.json"])
        self.assertEqual(kind, CHANGE_METADATA)
        self.assertTrue(should_prepare_pr(kind))
        self.assertIn("not persisted on the default branch until", pr_body(kind))

    def test_no_change_prepares_no_pr(self):
        kind = classify_changes([])
        self.assertEqual(kind, CHANGE_NONE)
        self.assertFalse(should_prepare_pr(kind))

    def test_source_change_wins_over_metadata(self):
        self.assertEqual(
            classify_changes(
                ["data/submissions/codeforces.json", "submissions/codeforces/1A/1.cpp"]
            ),
            CHANGE_SOURCE,
        )
        self.assertEqual(classify_changes(["data/validation/ledger.json"]), CHANGE_SOURCE)

    def test_pending_guard_matches_both_pr_titles(self):
        self.assertTrue(guard_matches_title(pr_title(CHANGE_METADATA)))
        self.assertTrue(guard_matches_title(pr_title(CHANGE_SOURCE)))
        workflow = (
            Path(__file__).resolve().parent.parent
            / ".github/workflows/import-accepted-submissions.yml"
        ).read_text(encoding="utf-8")
        self.assertIn("Import accepted submissions in:title", workflow)


if __name__ == "__main__":
    unittest.main()
