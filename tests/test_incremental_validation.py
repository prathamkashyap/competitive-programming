"""
Synthetic tests for the incremental, content-aware validation ledger.

No compiler is invoked: every test injects a fake compile function. No real
platform source is used.
"""

import hashlib
import json
import tempfile
import unittest
from datetime import datetime, timezone
from pathlib import Path

from scripts.import_submissions.importer import run_import
from scripts.import_submissions.manifest import verify_manifests
from scripts.validation.discovery import derive_target_metadata, parse_name_status
from scripts.validation.ledger import LedgerError, ValidationLedger, record_is_reusable
from scripts.validation.models import (
    CompileResult,
    FileChange,
    ValidationTarget,
)
from scripts.validation.profile import (
    build_profile,
    normalize_version_text,
    profile_fingerprint,
)
from scripts.validation.runner import run_validation

NOW = datetime(2026, 1, 2, 3, 4, 5, tzinfo=timezone.utc)
SOURCE_A = "int main() { return 0; }\n"
SOURCE_B = "int main() { return 1; }\n"


class FakeCompiler:
    """Injected compile function with per-basename outcomes."""

    def __init__(self, default=None, outcomes=None):
        self.default = default or CompileResult(success=True)
        self.outcomes = outcomes or {}
        self.calls = []

    def __call__(self, path, compiler, flags):
        name = Path(path).name
        self.calls.append(Path(path).as_posix())
        outcome = self.outcomes.get(name, self.default)
        if isinstance(outcome, Exception):
            raise outcome
        return outcome


class FakeImportClient:
    def __init__(self, pages):
        self.pages = pages

    def verify_handle(self):
        return "prathamkashyap"

    def fetch_status_page(self, from_index, count=100, include_sources=True):
        index = from_index // count
        return self.pages[index] if index < len(self.pages) else []


def raw_submission(submission_id, source, verdict="OK", language="GNU C++17"):
    return {
        "id": submission_id,
        "verdict": verdict,
        "creationTimeSeconds": 1704100000,
        "programmingLanguage": language,
        "problem": {"contestId": 1701, "index": "A", "name": "Synthetic Problem"},
        "source": source,
    }


def make_profile(version="fakecc 1.0", flags=None, implementation="impl-v1"):
    flags = flags or ["-Wall", "-Wextra"]
    return build_profile(
        validator_version="2.0.0",
        compiler="fakecc",
        compiler_version=version,
        standard="c++20",
        flags=flags,
        implementation_sha256=implementation,
        os_name="linux",
        machine="x86_64",
        language_rules={"language": "cpp", "extensions": [".cpp", ".cc", ".cxx"]},
    )


def make_toolchain(version="fakecc 1.0", flags=None):
    flags = flags or ["-Wall", "-Wextra"]
    return {
        "compiler": "fakecc",
        "version": version,
        "standard": "c++20",
        "flags": list(flags),
    }


def assert_no_source_fields(testcase, node):
    if isinstance(node, dict):
        for key, value in node.items():
            testcase.assertNotIn(key, {"source", "source_code", "code", "content"})
            assert_no_source_fields(testcase, value)
    elif isinstance(node, list):
        for item in node:
            assert_no_source_fields(testcase, item)


class ValidationTestCase(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.ledger_path = self.root / "data" / "validation" / "cpp-ledger.json"
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def write(self, relative, content):
        path = self.root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8", newline="")
        return path

    def run_validation(
        self,
        compiler,
        changes=None,
        force=False,
        profile=None,
        toolchain=None,
        scan_roots=None,
    ):
        return run_validation(
            repo_root=self.root,
            ledger_path=self.ledger_path,
            profile=profile or make_profile(),
            toolchain=toolchain or make_toolchain(),
            compiler="fakecc",
            flags=["-Wall", "-Wextra"],
            compile_fn=compiler,
            changes=changes,
            scan_roots=scan_roots,
            force=force,
            now=NOW,
            manifest_dir=self.manifest_dir,
        )

    def ledger_json(self):
        return json.loads(self.ledger_path.read_text(encoding="utf-8"))

    def records(self):
        return self.ledger_json()["records"]


class TestFirstRunAndSkip(ValidationTestCase):
    def test_first_time_validation_records_metadata_only(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        compiler = FakeCompiler()

        report = self.run_validation(compiler)

        self.assertEqual(report.validated, 1)
        self.assertEqual(report.skipped, 0)
        self.assertTrue(report.ledger_saved)
        self.assertEqual(len(compiler.calls), 1)

        record = self.records()["codeforces/800/a.cpp"]
        self.assertEqual(record["path"], "codeforces/800/a.cpp")
        self.assertEqual(record["sha256"], hashlib.sha256(SOURCE_A.encode()).hexdigest())
        self.assertEqual(record["platform"], "codeforces")
        self.assertEqual(record["language"], "cpp")
        self.assertIsNone(record["submission_id"])
        self.assertEqual(record["result"], "passed")
        self.assertEqual(record["validator_version"], "2.0.0")
        self.assertEqual(record["validation_profile"], profile_fingerprint(make_profile()))
        self.assertEqual(record["toolchain"]["compiler"], "fakecc")
        self.assertEqual(record["toolchain"]["version"], "fakecc 1.0")
        self.assertEqual(record["validated_at"], NOW.isoformat())
        assert_no_source_fields(self, record)
        self.assertNotIn(SOURCE_A, self.ledger_path.read_text(encoding="utf-8"))

    def test_unchanged_validated_file_is_skipped_across_runs(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())
        before = self.ledger_path.read_bytes()

        compiler = FakeCompiler()
        report = self.run_validation(compiler)

        self.assertEqual(report.validated, 0)
        self.assertEqual(report.skipped, 1)
        self.assertEqual(compiler.calls, [])
        self.assertEqual(self.ledger_path.read_bytes(), before)
        self.assertEqual(len(ValidationLedger.load(self.ledger_path)), 1)

    def test_content_modification_revalidates(self):
        path = self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())
        path.write_text(SOURCE_B, encoding="utf-8", newline="")

        compiler = FakeCompiler()
        report = self.run_validation(compiler)

        self.assertEqual(report.validated, 1)
        self.assertEqual(report.revalidated, 1)
        self.assertEqual(len(compiler.calls), 1)
        self.assertEqual(
            self.records()["codeforces/800/a.cpp"]["sha256"],
            hashlib.sha256(SOURCE_B.encode()).hexdigest(),
        )

    def test_missing_ledger_starts_empty_with_notice(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        report = self.run_validation(FakeCompiler())
        self.assertTrue(any("not found" in error for error in report.errors))
        self.assertEqual(report.validated, 1)
        self.assertTrue(self.ledger_path.exists())


class TestRenameMoveDelete(ValidationTestCase):
    def test_rename_revalidates_even_with_identical_content(self):
        old = self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())
        new = self.root / "codeforces/800/b.cpp"
        old.rename(new)

        compiler = FakeCompiler()
        report = self.run_validation(
            compiler,
            changes=[FileChange("R100", "codeforces/800/b.cpp", "codeforces/800/a.cpp")],
        )

        self.assertEqual(report.deleted, 1)
        self.assertEqual(report.validated, 1)
        self.assertEqual(report.revalidated, 1)
        self.assertEqual(compiler.calls, [new.as_posix()])
        records = self.records()
        self.assertNotIn("codeforces/800/a.cpp", records)
        self.assertIn("codeforces/800/b.cpp", records)

    def test_move_to_other_directory_revalidates(self):
        old = self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())
        new = self.root / "codeforces/900/a.cpp"
        new.parent.mkdir(parents=True)
        old.rename(new)

        compiler = FakeCompiler()
        report = self.run_validation(
            compiler,
            changes=[FileChange("R100", "codeforces/900/a.cpp", "codeforces/800/a.cpp")],
        )

        self.assertEqual(report.validated, 1)
        self.assertEqual(report.revalidated, 1)
        self.assertEqual(compiler.calls, [new.as_posix()])

    def test_deletion_removes_record_without_compiling(self):
        path = self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())
        self.manifest_dir.mkdir(parents=True)
        (self.manifest_dir / "codeforces.json").write_text(
            json.dumps(
                {
                    "submissions": [
                        {
                            "submission_id": "1",
                            "source_path": "codeforces/800/a.cpp",
                        }
                    ]
                }
            )
        )
        path.unlink()

        compiler = FakeCompiler()
        report = self.run_validation(
            compiler, changes=[FileChange("D", "codeforces/800/a.cpp")]
        )

        self.assertEqual(report.deleted, 1)
        self.assertEqual(report.validated, 0)
        self.assertEqual(report.skipped, 0)
        self.assertEqual(compiler.calls, [])
        self.assertEqual(self.records(), {})
        self.assertTrue(report.stale_manifest_references)
        self.assertFalse(report.ok)

    def test_prune_is_scope_aware(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        ledger = ValidationLedger()
        ledger.put({"path": "codeforces/800/a.cpp"})
        ledger.put({"path": "codeforces/800/gone.cpp"})
        ledger.put({"path": "submissions/codeforces/1A/1.cpp"})
        ledger.save(self.ledger_path)

        report = self.run_validation(FakeCompiler())

        self.assertEqual(report.deleted, 1)
        records = self.records()
        self.assertIn("codeforces/800/a.cpp", records)
        self.assertIn("submissions/codeforces/1A/1.cpp", records)
        self.assertNotIn("codeforces/800/gone.cpp", records)


class TestSubmissionIdentity(ValidationTestCase):
    def test_new_submission_ids_validate_even_with_identical_content(self):
        self.write("submissions/codeforces/1A/100.cpp", SOURCE_A)
        self.write("submissions/codeforces/1A/101.cpp", SOURCE_A)

        compiler = FakeCompiler()
        report = self.run_validation(compiler, scan_roots=["submissions"])
        self.assertEqual(report.validated, 2)
        self.assertEqual(len(compiler.calls), 2)

        compiler = FakeCompiler()
        report = self.run_validation(compiler, scan_roots=["submissions"])
        self.assertEqual(report.skipped, 2)
        self.assertEqual(compiler.calls, [])

    def test_metadata_change_is_not_reusable(self):
        self.write("submissions/codeforces/1A/100.cpp", SOURCE_A)
        self.run_validation(FakeCompiler(), scan_roots=["submissions"])
        record = self.records()["submissions/codeforces/1A/100.cpp"]
        fingerprint = profile_fingerprint(make_profile())

        base = dict(
            path="submissions/codeforces/1A/100.cpp",
            absolute_path=self.root / "submissions/codeforces/1A/100.cpp",
            sha256=record["sha256"],
            platform="codeforces",
            language="cpp",
            submission_id="100",
        )
        self.assertTrue(
            record_is_reusable(record, ValidationTarget(**base), fingerprint)
        )
        self.assertFalse(
            record_is_reusable(
                record, ValidationTarget(**{**base, "platform": "codechef"}), fingerprint
            )
        )
        self.assertFalse(
            record_is_reusable(
                record, ValidationTarget(**{**base, "language": "python"}), fingerprint
            )
        )
        self.assertFalse(
            record_is_reusable(
                record, ValidationTarget(**{**base, "submission_id": "999"}), fingerprint
            )
        )

    def test_identical_duplicate_submission_is_imported_once_and_validated_once(self):
        client = FakeImportClient(
            [[raw_submission(1, SOURCE_A), raw_submission(1, SOURCE_A)]]
        )
        import_report = run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            max_pages=1,
            page_size=100,
            now=NOW,
        )
        self.assertEqual(import_report.imported, 1)
        self.assertEqual(import_report.duplicates, 1)
        archive = list((self.root / "submissions").rglob("*.cpp"))
        self.assertEqual(len(archive), 1)

        compile_report = self.run_validation(FakeCompiler(), scan_roots=["submissions"])
        self.assertEqual(compile_report.validated, 1)

    def test_conflicting_submission_content_is_preserved_and_not_validated(self):
        existing = "int existing_content;\n"
        incoming = "int incoming_content;\n"
        target = self.write("submissions/codeforces/1701A/1.cpp", existing)

        client = FakeImportClient([[raw_submission(1, incoming)]])
        import_report = run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            max_pages=1,
            page_size=100,
            now=NOW,
        )
        self.assertEqual(import_report.collisions, 1)
        self.assertEqual(target.read_text(encoding="utf-8"), existing)

        self.run_validation(FakeCompiler(), scan_roots=["submissions"])
        record = self.records()["submissions/codeforces/1701A/1.cpp"]
        self.assertEqual(record["sha256"], hashlib.sha256(existing.encode()).hexdigest())
        self.assertNotEqual(record["sha256"], hashlib.sha256(incoming.encode()).hexdigest())


class TestProfilesAndForce(ValidationTestCase):
    def test_profile_change_escalates_changed_run_to_full(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.write("codeforces/800/b.cpp", SOURCE_B)
        self.run_validation(FakeCompiler())

        compiler = FakeCompiler()
        report = self.run_validation(
            compiler,
            changes=[FileChange("M", "codeforces/800/a.cpp")],
            profile=make_profile(flags=["-O2"]),
            toolchain=make_toolchain(flags=["-O2"]),
        )

        self.assertTrue(report.profile_escalated)
        self.assertEqual(report.mode, "full")
        self.assertEqual(report.validated, 2)
        self.assertEqual(report.revalidated, 2)
        self.assertEqual(len(compiler.calls), 2)

    def test_compiler_version_change_escalates(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())

        compiler = FakeCompiler()
        report = self.run_validation(
            compiler,
            changes=[FileChange("M", "codeforces/800/a.cpp")],
            profile=make_profile(version="fakecc 2.0"),
            toolchain=make_toolchain(version="fakecc 2.0"),
        )

        self.assertTrue(report.profile_escalated)
        self.assertEqual(report.validated, 1)
        self.assertEqual(len(compiler.calls), 1)

    def test_force_revalidates_everything(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.write("codeforces/800/b.cpp", SOURCE_B)
        self.run_validation(FakeCompiler())

        compiler = FakeCompiler()
        report = self.run_validation(compiler, force=True)

        self.assertEqual(report.mode, "forced")
        self.assertEqual(report.validated, 2)
        self.assertEqual(report.revalidated, 2)
        self.assertEqual(report.skipped, 0)
        self.assertEqual(len(compiler.calls), 2)

    def test_docs_only_change_does_not_recompile(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.write("codeforces/800/b.cpp", SOURCE_B)
        self.run_validation(FakeCompiler())
        before = self.ledger_path.read_bytes()

        compiler = FakeCompiler()
        report = self.run_validation(
            compiler,
            changes=[
                FileChange("M", "README.md"),
                FileChange("M", "docs/README.md"),
            ],
        )

        self.assertEqual(compiler.calls, [])
        self.assertEqual(report.validated, 0)
        self.assertEqual(report.skipped, 0)
        self.assertEqual(self.ledger_path.read_bytes(), before)

    def test_profile_fingerprint_is_deterministic_and_sensitive(self):
        base = make_profile()
        self.assertEqual(profile_fingerprint(base), profile_fingerprint(make_profile()))
        self.assertNotEqual(
            profile_fingerprint(base), profile_fingerprint(make_profile(flags=["-O2"]))
        )
        self.assertNotEqual(
            profile_fingerprint(base),
            profile_fingerprint(make_profile(implementation="impl-v2")),
        )
        self.assertEqual(
            normalize_version_text("  fakecc   1.0\nbuild date"),
            "fakecc 1.0",
        )


class TestFailuresAndPersistence(ValidationTestCase):
    def test_failed_validation_is_not_recorded(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        compiler = FakeCompiler(default=CompileResult(success=False, error="boom"))

        report = self.run_validation(compiler)

        self.assertEqual(report.failed, 1)
        self.assertFalse(report.ledger_saved)
        self.assertEqual(report.ledger_records, 0)
        self.assertFalse(self.ledger_path.exists())

    def test_environment_blocked_is_not_recorded(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        compiler = FakeCompiler(
            default=CompileResult(success=False, skip_reason="Skipped: environment")
        )

        report = self.run_validation(compiler)

        self.assertEqual(report.unsupported, 1)
        self.assertEqual(report.validated, 0)
        self.assertFalse(self.ledger_path.exists())

    def test_interrupted_validation_leaves_ledger_untouched(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())
        before = self.ledger_path.read_bytes()
        self.write("codeforces/800/b.cpp", SOURCE_B)

        def interrupted(path, compiler, flags):
            if Path(path).name == "b.cpp":
                raise RuntimeError("interrupted")
            return CompileResult(success=True)

        with self.assertRaises(RuntimeError):
            self.run_validation(interrupted)
        self.assertEqual(self.ledger_path.read_bytes(), before)

    def test_corrupted_ledger_is_rejected(self):
        self.ledger_path.parent.mkdir(parents=True)
        self.ledger_path.write_text("{not json", encoding="utf-8")
        with self.assertRaises(LedgerError):
            ValidationLedger.load(self.ledger_path)

        self.ledger_path.write_text(
            json.dumps({"schema_version": 99, "records": {}}), encoding="utf-8"
        )
        with self.assertRaises(LedgerError):
            ValidationLedger.load(self.ledger_path)

        self.ledger_path.write_text(
            json.dumps(
                {
                    "schema_version": 1,
                    "records": {"x.cpp": {"path": "x.cpp", "source": "secret"}},
                }
            ),
            encoding="utf-8",
        )
        with self.assertRaises(LedgerError):
            ValidationLedger.load(self.ledger_path)

    def test_separate_runs_share_ledger_state(self):
        self.write("codeforces/800/a.cpp", SOURCE_A)
        self.run_validation(FakeCompiler())

        reloaded = ValidationLedger.load(self.ledger_path)
        self.assertEqual(len(reloaded), 1)
        self.assertIn("codeforces/800/a.cpp", reloaded.records)

    def test_name_status_parsing_text_and_nul(self):
        text = b"M\tREADME.md\nR100\told.cpp\tnew.cpp\nD\tgone.cpp\nA\tnew2.cpp\n"
        changes = parse_name_status(text)
        self.assertEqual(changes[0].code, "M")
        self.assertEqual(changes[1].old_path, "old.cpp")
        self.assertEqual(changes[1].path, "new.cpp")
        self.assertEqual(changes[2].code, "D")
        self.assertEqual(changes[3].path, "new2.cpp")

        nul = b"M\0README.md\0R100\0old.cpp\0new.cpp\0D\0gone.cpp\0"
        changes = parse_name_status(nul)
        self.assertEqual(len(changes), 3)
        self.assertEqual(changes[1].path, "new.cpp")
        self.assertEqual(changes[2].path, "gone.cpp")

    def test_path_metadata_derivation(self):
        self.assertEqual(
            derive_target_metadata("submissions/codeforces/1A/100.cpp")["submission_id"],
            "100",
        )
        self.assertEqual(
            derive_target_metadata("submissions/codeforces/1A/100.cpp")["platform"],
            "codeforces",
        )
        self.assertIsNone(derive_target_metadata("codeforces/800/a.cpp")["submission_id"])
        self.assertEqual(
            derive_target_metadata("codeforces/800/a.cpp")["platform"], "codeforces"
        )


class TestManifestVerification(ValidationTestCase):
    def test_manifest_verification_detects_missing_and_mismatched_files(self):
        client = FakeImportClient([[raw_submission(1, SOURCE_A)]])
        run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=False,
            max_pages=1,
            page_size=100,
            now=NOW,
        )

        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(result["verified"], 1)
        self.assertEqual(result["missing_files"], [])
        self.assertEqual(result["hash_mismatches"], [])

        target = self.root / "submissions/codeforces/1701A/1.cpp"
        target.write_text(SOURCE_B, encoding="utf-8", newline="")
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["hash_mismatches"]), 1)
        self.assertNotIn(SOURCE_B, json.dumps(result))

        target.unlink()
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["missing_files"]), 1)


if __name__ == "__main__":
    unittest.main()
