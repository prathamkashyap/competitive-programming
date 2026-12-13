"""
Regression tests for the independent audit findings.

All fixtures are synthetic, network access is mocked, and temporary files are
confined to temporary directories.
"""

import contextlib
import hashlib
import io
import json
import os
import tempfile
import unittest
from datetime import datetime, timedelta, timezone
from pathlib import Path
from unittest.mock import MagicMock, patch

import scripts.generate_stats as generate_stats
from scripts.import_submissions import __main__ as importer_cli
from scripts.import_submissions.environment import (
    LocalExecutionError,
    require_github_hosted_runner,
)
from scripts.import_submissions.importer import run_import
from scripts.import_submissions.manifest import (
    empty_manifest,
    load_manifest,
    save_manifest,
    verify_manifests,
)
from scripts.validation.java import (
    declared_package,
    public_type_name,
    validate_java,
)
from scripts.validation.ledger import (
    merge_ledger_documents_3way,
    reconcile_ledger_records,
)
from scripts.validation.models import CompileResult, FileChange
from scripts.validation.profile import build_profile
from scripts.validation.runner import _resolve_changed_path, run_validation
from scripts.validation.validators import ValidatorContext

NOW = datetime(2026, 3, 4, 5, 6, 7, tzinfo=timezone.utc)
SOURCE = "int main() { return 0; }\n"


def record(path, sha="a" * 64, timestamp="2026-01-01T00:00:00+00:00", language="cpp"):
    return {
        "path": path,
        "sha256": sha,
        "platform": "codeforces",
        "language": language,
        "submission_id": None,
        "validation_profile": "profile",
        "result": "passed",
        "validated_at": timestamp,
    }


def document(*records):
    return {
        "schema_version": 2,
        "records": {item["path"]: item for item in records},
    }


def context(language, validate_fn=None, version="1.0", implementation=None):
    return ValidatorContext(
        language=language,
        profile=build_profile(
            validator_version="1.0",
            compiler=language,
            compiler_version=version,
            standard="default",
            flags=[],
            implementation_sha256=implementation or ("impl-" + language),
            os_name="linux",
            machine="x86_64",
            language_rules={"language": language},
            language=language,
        ),
        toolchain={
            "compiler": language,
            "version": version,
            "standard": "default",
            "flags": [],
        },
        validator_version="1.0",
        validate_fn=validate_fn or (lambda path: CompileResult(success=True)),
    )


def raw_submission(
    submission_id,
    source=SOURCE,
    language="GNU C++17",
    verdict="OK",
    contest=1701,
    index="A",
):
    item = {
        "id": submission_id,
        "verdict": verdict,
        "creationTimeSeconds": 1704100000,
        "programmingLanguage": language,
        "problem": {"contestId": contest, "index": index, "name": "Synthetic"},
    }
    if source is not None:
        item["source"] = source
    return item


class FakeClient:
    def __init__(self, pages):
        self.pages = pages

    def verify_handle(self):
        return "prathamkashyap"

    def fetch_status_page(self, from_index, count=100, include_sources=True):
        index = from_index // count
        return self.pages[index] if index < len(self.pages) else []


class TempRepoTestCase(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def write(self, relative, content):
        path = self.root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8", newline="")
        return path


class TestConcurrentDeletionMerge(unittest.TestCase):
    def test_deletion_is_not_resurrected_in_either_order(self):
        base = document(record("A.cpp", timestamp="2026-01-01T00:00:00+00:00"))
        a_validated = document(record("A.cpp", sha="1" * 64, timestamp="2026-01-02T00:00:00+00:00"))
        b_validated = document(
            record("A.cpp", timestamp="2026-01-01T00:00:00+00:00"),
            record("B.cpp", sha="2" * 64, timestamp="2026-01-02T00:00:00+00:00"),
        )
        c_deleted = document()

        first = merge_ledger_documents_3way(base, a_validated, b_validated)
        forward = merge_ledger_documents_3way(base, first, c_deleted)

        first = merge_ledger_documents_3way(base, c_deleted, b_validated)
        reverse = merge_ledger_documents_3way(base, first, a_validated)

        for merged in (forward, reverse):
            self.assertNotIn("A.cpp", merged["records"])
            self.assertIn("B.cpp", merged["records"])

    def test_independent_validations_are_both_preserved(self):
        merged = merge_ledger_documents_3way(
            document(),
            document(record("A.cpp", sha="1" * 64)),
            document(record("B.cpp", sha="2" * 64)),
        )
        self.assertEqual(set(merged["records"]), {"A.cpp", "B.cpp"})

    def test_same_path_keeps_newer_record_deterministically(self):
        base = document(record("A.cpp", sha="0" * 64, timestamp="2026-01-01T00:00:00+00:00"))
        ours = document(record("A.cpp", sha="1" * 64, timestamp="2026-01-02T00:00:00+00:00"))
        theirs = document(record("A.cpp", sha="2" * 64, timestamp="2026-01-03T00:00:00+00:00"))

        forward = merge_ledger_documents_3way(base, ours, theirs)
        reverse = merge_ledger_documents_3way(base, theirs, ours)
        self.assertEqual(forward, reverse)
        self.assertEqual(forward["records"]["A.cpp"]["sha256"], "2" * 64)

    def test_rename_removes_old_path(self):
        base = document(record("old.cpp"))
        ours = document(record("new.cpp", sha="1" * 64))  # rename side
        theirs = document(record("old.cpp", sha="2" * 64, timestamp="2026-01-05T00:00:00+00:00"))

        merged = merge_ledger_documents_3way(base, ours, theirs)
        self.assertNotIn("old.cpp", merged["records"])
        self.assertIn("new.cpp", merged["records"])

    def test_new_source_while_another_job_runs(self):
        base = document(record("A.cpp"))
        ours = document(record("A.cpp"), record("New.cpp", sha="3" * 64))
        theirs = document(record("A.cpp", sha="4" * 64), record("B.cpp", sha="5" * 64))

        merged = merge_ledger_documents_3way(base, ours, theirs)
        self.assertEqual(set(merged["records"]), {"A.cpp", "B.cpp", "New.cpp"})
        self.assertEqual(merged["records"]["A.cpp"]["sha256"], "4" * 64)


class TestTreeReconciliation(TempRepoTestCase):
    def test_missing_and_changed_content_are_removed(self):
        kept = self.write("codeforces/800/kept.cpp", SOURCE)
        changed = self.write("codeforces/800/changed.cpp", SOURCE)
        records = {
            "codeforces/800/kept.cpp": record(
                "codeforces/800/kept.cpp",
                sha=hashlib.sha256(SOURCE.encode()).hexdigest(),
            ),
            "codeforces/800/changed.cpp": record(
                "codeforces/800/changed.cpp",
                sha=hashlib.sha256(b"different").hexdigest(),
            ),
            "codeforces/800/gone.cpp": record("codeforces/800/gone.cpp"),
        }

        reconciled, removed = reconcile_ledger_records(records, self.root)

        self.assertEqual(set(reconciled), {"codeforces/800/kept.cpp"})
        self.assertEqual(
            set(removed),
            {"codeforces/800/changed.cpp", "codeforces/800/gone.cpp"},
        )
        self.assertTrue(kept.exists())
        self.assertTrue(changed.exists())

    def test_scope_restriction_preserves_outside_records(self):
        self.write("codeforces/800/kept.cpp", SOURCE)
        records = {
            "codeforces/800/kept.cpp": record(
                "codeforces/800/kept.cpp",
                sha=hashlib.sha256(SOURCE.encode()).hexdigest(),
            ),
            "submissions/codeforces/1A/1.cpp": record("submissions/codeforces/1A/1.cpp"),
        }
        reconciled, removed = reconcile_ledger_records(
            records, self.root, roots=["codeforces"]
        )
        self.assertIn("submissions/codeforces/1A/1.cpp", reconciled)
        self.assertEqual(removed, [])

    def test_symlink_escape_is_removed(self):
        outside = self.root.parent / (self.root.name + "-outside")
        outside.mkdir()
        self.addCleanup(lambda: outside.rmdir())
        target = outside / "secret.cpp"
        target.write_text(SOURCE, encoding="utf-8")
        self.addCleanup(lambda: target.unlink())

        link = self.root / "link.cpp"
        os.symlink(target, link)

        records = {
            "link.cpp": record(
                "link.cpp", sha=hashlib.sha256(SOURCE.encode()).hexdigest()
            )
        }
        reconciled, removed = reconcile_ledger_records(records, self.root)
        self.assertEqual(reconciled, {})
        self.assertEqual(removed, ["link.cpp"])

    def test_reintroduced_with_different_content_is_removed(self):
        path = self.write("submissions/codeforces/1A/5.cpp", "new content\n")
        records = {
            "submissions/codeforces/1A/5.cpp": record(
                "submissions/codeforces/1A/5.cpp",
                sha=hashlib.sha256(b"old content\n").hexdigest(),
            )
        }
        reconciled, removed = reconcile_ledger_records(records, self.root)
        self.assertEqual(reconciled, {})
        self.assertEqual(removed, [path.relative_to(self.root).as_posix()])


class TestValidationOutputSafety(TempRepoTestCase):
    def test_symlinked_output_directory_is_refused(self):
        outside = self.root.parent / (self.root.name + "-artifact-outside")
        outside.mkdir()
        self.addCleanup(lambda: outside.rmdir())
        os.symlink(outside, self.root / ".validation_output")
        source = self.write("codeforces/800/a.cpp", SOURCE)

        from scripts.validation.cpp import compile_file

        failing = __import__("subprocess").CompletedProcess(
            ["cc"], 1, stdout="", stderr="synthetic failure"
        )
        with patch("scripts.validation.cpp.subprocess.run", return_value=failing):
            result = compile_file(source, "fakecc", ["-std=c++20"], self.root)

        self.assertFalse(result.success)
        self.assertEqual(result.error, "Unsafe validation output path")
        self.assertEqual(list(outside.iterdir()), [])


class TestChangedPathContainment(TempRepoTestCase):
    def test_valid_path_is_accepted(self):
        path = self.write("codeforces/800/a.cpp", SOURCE)
        self.assertEqual(_resolve_changed_path(self.root, "codeforces/800/a.cpp"), path)

    def test_absolute_and_traversal_paths_are_rejected(self):
        self.assertIsNone(_resolve_changed_path(self.root, "/etc/passwd.cpp"))
        self.assertIsNone(_resolve_changed_path(self.root, "../outside.cpp"))
        self.assertIsNone(_resolve_changed_path(self.root, "nested/../../outside.cpp"))
        self.assertIsNone(_resolve_changed_path(self.root, "codeforces\\800\\a.cpp"))

    def test_deleted_path_is_not_read(self):
        self.assertIsNone(_resolve_changed_path(self.root, "codeforces/800/deleted.cpp"))

    def test_symlinked_source_is_rejected(self):
        target = self.write("codeforces/800/real.cpp", SOURCE)
        link = self.root / "codeforces/800/link.cpp"
        os.symlink(target, link)
        self.assertIsNone(_resolve_changed_path(self.root, "codeforces/800/link.cpp"))

    def test_escaping_symlinked_parent_is_rejected(self):
        outside = self.root.parent / (self.root.name + "-parent-outside")
        outside.mkdir()
        self.addCleanup(lambda: outside.rmdir())
        target = outside / "escape.cpp"
        target.write_text(SOURCE, encoding="utf-8")
        self.addCleanup(lambda: target.unlink())

        os.symlink(outside, self.root / "alias")
        self.assertIsNone(_resolve_changed_path(self.root, "alias/escape.cpp"))

    def test_non_regular_file_is_rejected(self):
        fifo = self.root / "pipe.cpp"
        os.mkfifo(fifo)
        self.assertIsNone(_resolve_changed_path(self.root, "pipe.cpp"))

    def test_deleted_path_cleans_ledger_without_compiling(self):
        manifest_dir = self.root / "data/submissions"
        ledger_path = self.root / "data/validation/ledger.json"
        ledger_path.parent.mkdir(parents=True)
        ledger_path.write_text(
            json.dumps(document(record("codeforces/800/gone.cpp"))), encoding="utf-8"
        )
        calls = []

        report = run_validation(
            repo_root=self.root,
            ledger_path=ledger_path,
            validators={
                "cpp": context(
                    "cpp",
                    validate_fn=lambda path: calls.append(path)
                    or CompileResult(success=True),
                )
            },
            changes=[FileChange("D", "codeforces/800/gone.cpp")],
            manifest_dir=manifest_dir,
            now=NOW,
        )

        self.assertEqual(report.deleted, 1)
        self.assertEqual(calls, [])
        self.assertNotIn(
            "codeforces/800/gone.cpp",
            json.loads(ledger_path.read_text())["records"],
        )


class TestJavaLexicalScanning(unittest.TestCase):
    def test_commented_class_is_ignored(self):
        source = "/*\n public class Wrong {}\n*/\npublic class Right {}\n"
        self.assertEqual(public_type_name(source), "Right")

    def test_class_name_inside_string_is_ignored(self):
        source = 'class X { String s = "public class Fake {}"; }\npublic class Real {}\n'
        self.assertEqual(public_type_name(source), "Real")

    def test_comment_delimiters_inside_string(self):
        source = 'class X { String s = "/* not a comment"; }\npublic class Real {}\n'
        self.assertEqual(public_type_name(source), "Real")

    def test_multiline_comment_and_text_block(self):
        source = (
            "/* line\n public class Wrong\n */\n"
            'class X { String s = """\n public class AlsoWrong {}\n """; }\n'
            "public class Real {}\n"
        )
        self.assertEqual(public_type_name(source), "Real")

    def test_package_after_comment(self):
        source = "/* package fake.pkg; */\npackage real.pkg;\npublic class Real {}\n"
        self.assertEqual(declared_package(source), "real.pkg")

    def test_escaped_delimiters(self):
        source = 'class X { String s = "a \\" public class Fake {}"; }\npublic class Real {}\n'
        self.assertEqual(public_type_name(source), "Real")

    def test_validate_java_stages_correct_filename(self):
        class Runner:
            def __init__(self):
                self.args = None
                self.target = None

            def __call__(self, args, **kwargs):
                self.args = list(args)
                self.target = Path(args[-1])
                return __import__("subprocess").CompletedProcess(args, 0)

        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "100.java"
            path.write_text(
                "/* public class Wrong {} */\n"
                "package p.q;\n"
                "public class Solution {}\n",
                encoding="utf-8",
            )
            runner = Runner()
            result = validate_java(path, javac="javac", runner=runner)

        self.assertTrue(result.success)
        self.assertIn("-proc:none", runner.args)
        self.assertEqual(runner.target.name, "Solution.java")
        self.assertEqual(runner.target.parts[-3:], ("p", "q", "Solution.java"))


class TestEnvironmentGuard(unittest.TestCase):
    def test_guard_rejects_local_and_self_hosted(self):
        with self.assertRaises(LocalExecutionError):
            require_github_hosted_runner({})
        with self.assertRaises(LocalExecutionError):
            require_github_hosted_runner({"GITHUB_ACTIONS": "true"})
        with self.assertRaises(LocalExecutionError):
            require_github_hosted_runner(
                {"GITHUB_ACTIONS": "true", "RUNNER_ENVIRONMENT": "self-hosted"}
            )
        require_github_hosted_runner(
            {"GITHUB_ACTIONS": "true", "RUNNER_ENVIRONMENT": "github-hosted"}
        )

    def test_cli_rejects_local_retrieval_before_client_creation(self):
        with patch.dict(
            os.environ,
            {"CODEFORCES_API_KEY": "key", "CODEFORCES_API_SECRET": "secret"},
            clear=True,
        ), patch.object(importer_cli, "CodeforcesClient") as client:
            self.assertEqual(importer_cli.main(["--dry-run"]), 2)
            client.assert_not_called()

    def test_cli_rejects_local_dry_run_too(self):
        with patch.dict(
            os.environ,
            {"CODEFORCES_API_KEY": "key", "CODEFORCES_API_SECRET": "secret"},
            clear=True,
        ), patch.object(importer_cli, "CodeforcesClient") as client:
            self.assertEqual(importer_cli.main(["--dry-run", "--max-pages", "0"]), 2)
            client.assert_not_called()

    def test_capabilities_works_locally(self):
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            self.assertEqual(importer_cli.main(["--capabilities"]), 0)
        self.assertIn("codeforces", output.getvalue())

    def test_hosted_dry_run_does_not_build_validator(self):
        report = MagicMock()
        report.summary_lines.return_value = []
        with patch.dict(
            os.environ,
            {
                "GITHUB_ACTIONS": "true",
                "RUNNER_ENVIRONMENT": "github-hosted",
                "CODEFORCES_API_KEY": "key",
                "CODEFORCES_API_SECRET": "secret",
            },
            clear=True,
        ), patch.object(importer_cli, "CodeforcesClient"), patch.object(
            importer_cli, "run_import", return_value=report
        ) as run:
            self.assertEqual(importer_cli.main(["--dry-run"]), 0)
            self.assertTrue(run.call_args.kwargs["dry_run"])
            self.assertIsNone(run.call_args.kwargs["validate_fn"])

    def test_hosted_import_wires_validator(self):
        report = MagicMock()
        report.summary_lines.return_value = []
        with patch.dict(
            os.environ,
            {
                "GITHUB_ACTIONS": "true",
                "RUNNER_ENVIRONMENT": "github-hosted",
                "CODEFORCES_API_KEY": "key",
                "CODEFORCES_API_SECRET": "secret",
            },
            clear=True,
        ), patch.object(importer_cli, "CodeforcesClient"), patch.object(
            importer_cli, "run_import", return_value=report
        ) as run:
            self.assertEqual(importer_cli.main(["--validate-sources"]), 0)
            self.assertIsNotNone(run.call_args.kwargs["validate_fn"])


class TestUnresolvedRecovery(TempRepoTestCase):
    def _run(self, pages, now=NOW, retry_days=7, rescan=None):
        return run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=FakeClient(pages),
            repo_root=self.root,
            manifest_dir=self.root / "data/submissions",
            dry_run=False,
            max_pages=0,
            page_size=2,
            now=now,
            retry_unresolved_after_days=retry_days,
            rescan_unresolved=rescan,
        )

    def _manifest(self):
        return load_manifest(self.root / "data/submissions/codeforces.json", "codeforces")

    def test_skipped_submission_is_recovered_by_due_rescan(self):
        pages = [
            [raw_submission(10), raw_submission(9)],
            [raw_submission(8), raw_submission(7)],
            [raw_submission(6), raw_submission(5, source=None)],
            [],
        ]
        self._run(pages)
        manifest = self._manifest()
        self.assertIn("5", manifest["unresolved"])
        self.assertEqual(manifest["unresolved"]["5"]["reason"], "missing_source")
        self.assertEqual(manifest["unresolved"]["5"]["attempts"], 1)

        pages[2] = [raw_submission(6), raw_submission(5)]
        not_due = self._run(pages, now=NOW + timedelta(days=1))
        self.assertFalse(not_due.rescan_unresolved)
        self.assertIn("5", self._manifest()["unresolved"])

        due = self._run(pages, now=NOW + timedelta(days=8))
        self.assertTrue(due.rescan_unresolved)
        self.assertEqual(due.mode, "full")
        self.assertNotIn("5", self._manifest()["unresolved"])
        self.assertTrue(
            (self.root / "submissions/codeforces/1701A/5.cpp").exists()
        )

    def test_unsupported_language_becomes_eligible(self):
        pages = [[raw_submission(5, language="WeirdLang 1.0")], []]
        self._run(pages)
        self.assertEqual(
            self._manifest()["unresolved"]["5"]["reason"], "unsupported_language"
        )

        with patch(
            "scripts.import_submissions.codeforces.extension_for_language",
            return_value=".cpp",
        ):
            report = self._run(pages, now=NOW + timedelta(days=8))

        self.assertEqual(report.imported, 1)
        self.assertNotIn("5", self._manifest()["unresolved"])

    def test_collision_is_recorded_and_archive_preserved(self):
        target = self.write("submissions/codeforces/1701A/5.cpp", "existing\n")
        pages = [[raw_submission(5, source="incoming\n")], []]

        report = self._run(pages)

        self.assertEqual(report.collisions, 1)
        self.assertEqual(target.read_text(), "existing\n")
        self.assertEqual(self._manifest()["unresolved"]["5"]["reason"], "collision")

    def test_unresolved_metadata_contains_no_source(self):
        secret_source = "this_source_must_not_be_persisted\n"
        pages = [[raw_submission(5, source=secret_source, language="WeirdLang 1.0")], []]
        self._run(pages)
        manifest_text = (
            self.root / "data/submissions/codeforces.json"
        ).read_text(encoding="utf-8")
        self.assertNotIn(secret_source, manifest_text)
        entry = self._manifest()["unresolved"]["5"]
        self.assertEqual(entry["language"], "WeirdLang 1.0")
        self.assertNotIn("source", entry)


class TestExistingIdConflicts(TempRepoTestCase):
    def _run(self, raw):
        return run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=FakeClient([[raw], []]),
            repo_root=self.root,
            manifest_dir=self.root / "data/submissions",
            dry_run=False,
            max_pages=0,
            page_size=10,
            now=NOW,
        )

    def test_identical_content_is_confirmed_duplicate(self):
        source = "int main() { return 0; }\n"
        self._run(raw_submission(1, source=source))
        report = self._run(raw_submission(1, source=source))
        self.assertEqual(report.existing, 1)
        self.assertEqual(report.confirmed_duplicates, 1)
        self.assertEqual(report.collisions, 0)

    def test_conflicting_content_is_collision(self):
        source = "int main() { return 0; }\n"
        path = self.write("submissions/codeforces/1701A/1.cpp", source)
        self._run(raw_submission(1, source=source))

        report = self._run(raw_submission(1, source="int main() { return 9; }\n"))

        self.assertEqual(report.collisions, 1)
        self.assertTrue(any("1" in error for error in report.errors))
        self.assertEqual(path.read_text(), source)

    def test_recorded_hash_mismatch_is_integrity_failure(self):
        source = "int main() { return 0; }\n"
        path = self.write("submissions/codeforces/1701A/1.cpp", source)
        self._run(raw_submission(1, source=source))
        path.write_text("tampered\n", encoding="utf-8")

        report = self._run(raw_submission(1, source="tampered\n"))

        self.assertEqual(report.integrity_failures, 1)
        self.assertEqual(report.collisions, 1)
        self.assertEqual(path.read_text(), "tampered\n")


class TestManifestVerificationExtended(TempRepoTestCase):
    def setUp(self):
        super().setUp()
        self.manifest_dir = self.root / "data/submissions"
        self.archive = self.write("submissions/codeforces/1A/1.cpp", SOURCE)
        self.sha = hashlib.sha256(SOURCE.encode()).hexdigest()

    def _entry(self, submission_id="1", source_path=None, language="GNU C++17", sha=None):
        entry = {
            "submission_id": submission_id,
            "source_path": source_path or "submissions/codeforces/1A/1.cpp",
            "language": language,
        }
        if sha is not False:
            entry["source_sha256"] = sha or self.sha
        return entry

    def _write_manifest(self, entries, unresolved=None):
        self.manifest_dir.mkdir(parents=True, exist_ok=True)
        document = {
            "platform": "codeforces",
            "account_handle": "u",
            "submissions": entries,
        }
        if unresolved is not None:
            document["unresolved"] = unresolved
        (self.manifest_dir / "codeforces.json").write_text(
            json.dumps(document), encoding="utf-8"
        )

    def test_valid_manifest_has_no_problems(self):
        self._write_manifest([self._entry()])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(result["verified"], 1)
        for key in (
            "missing_files",
            "hash_mismatches",
            "duplicate_identities",
            "duplicate_paths",
            "orphan_files",
            "unsafe_paths",
            "extension_mismatches",
        ):
            self.assertEqual(result[key], [], key)

    def test_duplicate_identity(self):
        self._write_manifest([self._entry(), self._entry()])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["duplicate_identities"]), 1)

    def test_same_numeric_id_on_different_platforms_is_not_duplicate(self):
        self._write_manifest([self._entry("1")])
        other_file = self.write("submissions/leetcode/1A/1.cpp", SOURCE)
        (self.manifest_dir / "leetcode.json").write_text(
            json.dumps(
                {
                    "platform": "leetcode",
                    "account_handle": "u",
                    "submissions": [
                        {
                            "submission_id": "1",
                            "source_path": other_file.relative_to(self.root).as_posix(),
                            "language": "GNU C++17",
                            "source_sha256": self.sha,
                        }
                    ],
                }
            ),
            encoding="utf-8",
        )
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(result["duplicate_identities"], [])
        self.assertEqual(result["verified"], 2)

    def test_duplicate_path(self):
        self._write_manifest([self._entry("1"), self._entry("2")])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["duplicate_paths"]), 1)

    def test_orphan_archive_file(self):
        self._write_manifest([self._entry()])
        self.write("submissions/codeforces/1A/orphan.cpp", SOURCE)
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertIn("submissions/codeforces/1A/orphan.cpp", result["orphan_files"])

    def test_missing_file(self):
        self.archive.unlink()
        self._write_manifest([self._entry()])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["missing_files"]), 1)

    def test_hash_mismatch(self):
        self.archive.write_text("different\n", encoding="utf-8")
        self._write_manifest([self._entry()])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["hash_mismatches"]), 1)

    def test_unsafe_path(self):
        self._write_manifest([self._entry(source_path="../outside.cpp")])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["unsafe_paths"]), 1)
        self.assertEqual(result["missing_files"], [])

    def test_extension_language_mismatch(self):
        self._write_manifest([self._entry(language="Python 3")])
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertEqual(len(result["extension_mismatches"]), 1)

    def test_archived_and_unresolved_warning(self):
        self._write_manifest([self._entry()], unresolved={"1": {"reason": "missing_source"}})
        result = verify_manifests(self.manifest_dir, self.root)
        self.assertTrue(any("both archived and unresolved" in item for item in result["warnings"]))


class TestGenerateStatsOutputs(TempRepoTestCase):
    def test_exact_generated_outputs(self):
        self.write("codeforces/800/a.cpp", "int main() { return 0; }\n")
        output = io.StringIO()
        with patch.object(generate_stats, "REPO_ROOT", self.root), contextlib.redirect_stdout(output):
            generate_stats.main()

        generated = {
            path.relative_to(self.root).as_posix()
            for path in (self.root / "docs/generated").rglob("*")
            if path.is_file()
        }
        self.assertEqual(
            generated,
            {
                "docs/generated/stats.md",
                "docs/generated/problem-index.md",
                "docs/generated/problem-index.json",
                "docs/generated/stats.json",
            },
        )


class TestWorkflowStaticChecks(unittest.TestCase):
    def _read(self, relative):
        root = Path(__file__).resolve().parent.parent
        return (root / relative).read_text(encoding="utf-8")

    def test_generated_stats_are_restored_before_rebase(self):
        text = self._read(".github/workflows/cpp-validation.yml")
        restore = text.index("git checkout --")
        rebase = text.index("git rebase \"origin/$branch\"")
        self.assertLess(restore, rebase)
        for name in ("stats.md", "problem-index.md", "problem-index.json", "stats.json"):
            self.assertIn("docs/generated/%s" % name, text)

    def test_dirty_tree_guard_exists(self):
        for workflow in (
            ".github/workflows/cpp-validation.yml",
            ".github/workflows/update-external-stats.yml",
        ):
            self.assertIn(
                "Refusing to rebase with a dirty working tree",
                self._read(workflow),
            )

    def test_pr_ref_is_not_interpolated_into_shell(self):
        text = self._read(".github/workflows/cpp-validation.yml")
        self.assertIn(
            "PR_HEAD_REF: ${{ github.event.pull_request.head.ref }}", text
        )
        self.assertIn('branch="$PR_HEAD_REF"', text)
        self.assertNotIn('branch="${{', text)

    def test_three_way_merge_uses_base_stage(self):
        text = self._read(".github/workflows/cpp-validation.yml")
        self.assertIn(":1:data/validation/ledger.json", text)
        self.assertIn('--base "$RUNNER_TEMP/ledger-base.json"', text)

    def test_stats_workflow_stages_all_generated_outputs(self):
        text = self._read(".github/workflows/update-external-stats.yml")
        for name in ("stats.md", "problem-index.md", "stats.json", "problem-index.json"):
            self.assertIn("docs/generated/%s" % name, text)

    def test_import_workflow_verifies_hosted_runner(self):
        text = self._read(".github/workflows/import-accepted-submissions.yml")
        self.assertIn('test "$GITHUB_ACTIONS" = "true"', text)
        self.assertIn('test "$RUNNER_ENVIRONMENT" = "github-hosted"', text)


if __name__ == "__main__":
    unittest.main()
