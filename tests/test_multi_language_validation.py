"""
Synthetic tests for multi-language incremental validation, ledger migration,
concurrent ledger merges, and importer validation integration.

No compiler is invoked and no real platform source is used.
"""

import hashlib
import json
import subprocess
import tempfile
import unittest
from datetime import datetime, timezone
from pathlib import Path

from scripts.import_submissions.importer import ImportValidationError, run_import
from scripts.validation.discovery import derive_target_metadata, language_for_extension
from scripts.validation.java import validate_java
from scripts.validation.ledger import (
    LEDGER_SCHEMA_VERSION,
    LedgerError,
    ValidationLedger,
    load_ledger,
    merge_ledger_documents,
)
from scripts.validation.models import CompileResult, FileChange, ValidationReport
from scripts.validation.profile import (
    build_profile,
    compute_implementation_hash,
)
from scripts.validation.python_lang import validate_python
from scripts.validation.runner import run_validation
from scripts.validation.validators import (
    ValidatorContext,
    implementation_files_for,
)

NOW = datetime(2026, 2, 3, 4, 5, 6, tzinfo=timezone.utc)


def make_profile(language="cpp", version="fake 1.0", flags=None, implementation=None):
    return build_profile(
        validator_version="1.0.0",
        compiler="%s-compiler" % language,
        compiler_version=version,
        standard="default",
        flags=flags or [],
        implementation_sha256=implementation or ("impl-%s" % language),
        os_name="linux",
        machine="x86_64",
        language_rules={"language": language, "extensions": []},
        language=language,
    )


def make_context(
    language,
    outcome=None,
    version="fake 1.0",
    flags=None,
    implementation=None,
    available=True,
    reason="",
):
    return ValidatorContext(
        language=language,
        profile=make_profile(language, version, flags, implementation),
        toolchain={
            "compiler": "%s-compiler" % language,
            "version": version,
            "standard": "default",
            "flags": list(flags or []),
        },
        validator_version="1.0.0",
        validate_fn=(
            (lambda path, outcome=outcome: outcome or CompileResult(success=True))
            if available
            else None
        ),
        available=available,
        unavailable_reason=reason,
    )


def counting_context(language, calls, version="fake 1.0", implementation=None):
    base = make_context(language, version=version, implementation=implementation)

    def validate(path):
        calls.append(str(path))
        return CompileResult(success=True)

    return ValidatorContext(
        language=base.language,
        profile=base.profile,
        toolchain=base.toolchain,
        validator_version=base.validator_version,
        validate_fn=validate,
    )


def raw_submission(submission_id, source, language="GNU C++17", verdict="OK"):
    return {
        "id": submission_id,
        "verdict": verdict,
        "creationTimeSeconds": 1704100000,
        "programmingLanguage": language,
        "problem": {"contestId": 1701, "index": "A", "name": "Synthetic Problem"},
        "source": source,
    }


class FakeImportClient:
    def __init__(self, pages):
        self.pages = pages

    def verify_handle(self):
        return "prathamkashyap"

    def fetch_status_page(self, from_index, count=100, include_sources=True):
        index = from_index // count
        return self.pages[index] if index < len(self.pages) else []


class MultiLanguageTestCase(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.ledger_path = self.root / "data" / "validation" / "ledger.json"
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def write(self, relative, content):
        path = self.root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8", newline="")
        return path

    def run_validation(
        self, validators, changes=None, force=False, scan_roots=None, extensions=None
    ):
        return run_validation(
            repo_root=self.root,
            ledger_path=self.ledger_path,
            validators=validators,
            changes=changes,
            scan_roots=scan_roots,
            force=force,
            now=NOW,
            manifest_dir=self.manifest_dir,
            extensions=extensions,
        )

    def records(self):
        return json.loads(self.ledger_path.read_text(encoding="utf-8"))["records"]


class TestPythonValidation(MultiLanguageTestCase):
    def test_first_time_validation_and_unchanged_skip(self):
        self.write("submissions/codeforces/1A/100.py", "value = 1\n")
        contexts = {"python": make_context("python")}

        report = self.run_validation(contexts, scan_roots=["submissions"])
        self.assertEqual(report.validated, 1)
        record = self.records()["submissions/codeforces/1A/100.py"]
        self.assertEqual(record["language"], "python")
        self.assertEqual(record["toolchain"]["version"], "fake 1.0")

        report = self.run_validation(
            {"python": make_context("python")}, scan_roots=["submissions"]
        )
        self.assertEqual(report.validated, 0)
        self.assertEqual(report.skipped, 1)
        self.assertEqual(report.language_counts["python"]["skipped"], 1)

    def test_content_change_revalidates(self):
        path = self.write("submissions/codeforces/1A/100.py", "value = 1\n")
        self.run_validation({"python": make_context("python")}, scan_roots=["submissions"])
        path.write_text("value = 2\n", encoding="utf-8")

        report = self.run_validation(
            {"python": make_context("python")}, scan_roots=["submissions"]
        )
        self.assertEqual(report.validated, 1)
        self.assertEqual(report.revalidated, 1)

    def test_profile_change_revalidates(self):
        self.write("submissions/codeforces/1A/100.py", "value = 1\n")
        self.run_validation({"python": make_context("python")}, scan_roots=["submissions"])

        report = self.run_validation(
            {"python": make_context("python", implementation="impl-python-v2")},
            changes=[FileChange("M", "submissions/codeforces/1A/100.py")],
            scan_roots=["submissions"],
        )
        self.assertTrue(report.profile_escalated)
        self.assertEqual(report.escalated_languages, ["python"])
        self.assertEqual(report.validated, 1)
        self.assertEqual(report.revalidated, 1)

    def test_python_validator_does_not_execute_or_write_bytecode(self):
        path = self.write(
            "work/marker.py",
            "from pathlib import Path\n"
            "Path(__file__).with_name('executed.marker').write_text('x')\n",
        )
        result = validate_python(path)
        self.assertTrue(result.success)
        self.assertFalse((path.parent / "executed.marker").exists())
        self.assertFalse((path.parent / "__pycache__").exists())

    def test_python_syntax_error_is_failure_without_source(self):
        path = self.write("work/broken.py", "def broken(:\n    pass\n")
        result = validate_python(path)
        self.assertFalse(result.success)
        self.assertIn("line", result.error)
        self.assertNotIn("def broken", result.error)


class FakeJavacRunner:
    def __init__(self, returncode=0):
        self.returncode = returncode
        self.calls = []
        self.args = None
        self.target = None
        self.source = None

    def __call__(self, args, **kwargs):
        self.args = list(args)
        self.calls.append(self.args)
        self.target = Path(args[-1])
        self.source = self.target.read_text(encoding="utf-8")
        return subprocess.CompletedProcess(args, self.returncode)


class TestJavaValidation(MultiLanguageTestCase):
    def test_compiles_with_package_structure_and_disables_annotation_processing(self):
        source = (
            "package com.example.solution;\n"
            "public class Solution { public static void main(String[] args) {} }\n"
        )
        path = self.write("submissions/codeforces/1A/100.java", source)
        runner = FakeJavacRunner(returncode=0)

        result = validate_java(path, javac="javac", runner=runner)

        self.assertTrue(result.success)
        self.assertIn("-proc:none", runner.args)
        self.assertEqual(runner.target.name, "Solution.java")
        self.assertEqual(
            runner.target.parts[-5:],
            ("src", "com", "example", "solution", "Solution.java"),
        )
        self.assertEqual(runner.source, source)
        self.assertIn("-d", runner.args)

    def test_compile_failure_is_not_success_and_hides_source(self):
        source = "public class Broken { this is not java }\n"
        path = self.write("submissions/codeforces/1A/101.java", source)
        runner = FakeJavacRunner(returncode=1)

        result = validate_java(path, javac="javac", runner=runner)

        self.assertFalse(result.success)
        self.assertEqual(result.error, "Java compilation failed")
        self.assertNotIn("this is not java", result.error)

    def test_java_first_time_and_skip(self):
        self.write("submissions/codeforces/1A/100.java", "class A {}\n")
        contexts = {"java": make_context("java")}

        report = self.run_validation(contexts, scan_roots=["submissions"])
        self.assertEqual(report.validated, 1)
        self.assertEqual(self.records()["submissions/codeforces/1A/100.java"]["language"], "java")

        report = self.run_validation(
            {"java": make_context("java")}, scan_roots=["submissions"]
        )
        self.assertEqual(report.skipped, 1)

    def test_java_content_change_revalidates(self):
        path = self.write("submissions/codeforces/1A/100.java", "class A {}\n")
        self.run_validation({"java": make_context("java")}, scan_roots=["submissions"])
        path.write_text("class B {}\n", encoding="utf-8")

        report = self.run_validation(
            {"java": make_context("java")}, scan_roots=["submissions"]
        )
        self.assertEqual(report.validated, 1)
        self.assertEqual(report.revalidated, 1)

    def test_java_toolchain_change_revalidates(self):
        self.write("submissions/codeforces/1A/100.java", "class A {}\n")
        self.run_validation({"java": make_context("java")}, scan_roots=["submissions"])

        report = self.run_validation(
            {"java": make_context("java", version="javac 22")},
            changes=[FileChange("M", "submissions/codeforces/1A/100.java")],
            scan_roots=["submissions"],
        )
        self.assertTrue(report.profile_escalated)
        self.assertEqual(report.revalidated, 1)

    def test_unavailable_java_is_unsupported_not_passed(self):
        self.write("submissions/codeforces/1A/100.java", "class A {}\n")
        context = make_context(
            "java", available=False, reason="Java compiler (javac) is not available"
        )

        report = self.run_validation({"java": context}, scan_roots=["submissions"])

        self.assertEqual(report.unsupported, 1)
        self.assertEqual(report.validated, 0)
        self.assertEqual(report.unsupported_languages, {"java": 1})
        self.assertFalse(self.ledger_path.exists())


class TestUnsupportedAndAvailability(MultiLanguageTestCase):
    def test_unregistered_language_is_reported(self):
        self.write("submissions/codeforces/1A/100.kt", "fun main() {}\n")
        report = self.run_validation(
            {"python": make_context("python")}, scan_roots=["submissions"]
        )
        self.assertEqual(report.unsupported, 1)
        self.assertEqual(report.unsupported_languages, {"kotlin": 1})
        self.assertFalse(self.ledger_path.exists())

    def test_validator_becoming_available_makes_file_eligible(self):
        self.write("submissions/codeforces/1A/100.py", "value = 1\n")

        first = self.run_validation(
            {"cpp": make_context("cpp")}, scan_roots=["submissions"]
        )
        self.assertEqual(first.unsupported, 1)
        self.assertEqual(first.validated, 0)

        second = self.run_validation(
            {"python": make_context("python")}, scan_roots=["submissions"]
        )
        self.assertEqual(second.validated, 1)
        self.assertIn("submissions/codeforces/1A/100.py", self.records())

    def test_extension_restriction_limits_scan(self):
        self.write("submissions/codeforces/1A/1.cpp", "int a;\n")
        self.write("submissions/codeforces/1A/2.py", "a = 1\n")
        report = self.run_validation(
            {"cpp": make_context("cpp"), "python": make_context("python")},
            scan_roots=["submissions"],
            extensions=[".cpp"],
        )
        self.assertEqual(report.validated, 1)
        self.assertNotIn("python", report.language_counts)

    def test_extension_language_mapping(self):
        self.assertEqual(language_for_extension(".cpp"), "cpp")
        self.assertEqual(language_for_extension(".py"), "python")
        self.assertEqual(language_for_extension(".java"), "java")
        self.assertEqual(language_for_extension(".kt"), "kotlin")
        self.assertIsNone(language_for_extension(".xyz"))
        self.assertEqual(
            derive_target_metadata("submissions/codeforces/1A/100.java")["language"],
            "java",
        )


class TestLedgerMigration(MultiLanguageTestCase):
    def _legacy_ledger(self):
        legacy = self.root / "data" / "validation" / "cpp-ledger.json"
        legacy.parent.mkdir(parents=True)
        legacy.write_text(
            json.dumps(
                {
                    "schema_version": 1,
                    "records": {
                        "codeforces/800/a.cpp": {
                            "path": "codeforces/800/a.cpp",
                            "sha256": "a" * 64,
                            "platform": "codeforces",
                            "language": "cpp",
                            "validation_profile": "old-profile",
                            "result": "passed",
                            "validated_at": NOW.isoformat(),
                        },
                        "codeforces/800/failed.cpp": {
                            "path": "codeforces/800/failed.cpp",
                            "sha256": "b" * 64,
                            "platform": "codeforces",
                            "validation_profile": "old-profile",
                            "result": "failed",
                        },
                        "codeforces/800/incomplete.cpp": {
                            "path": "codeforces/800/incomplete.cpp",
                            "result": "passed",
                        },
                    },
                }
            ),
            encoding="utf-8",
        )
        return legacy

    def test_v1_ledger_migrates_preserving_valid_cpp_records(self):
        legacy = self._legacy_ledger()

        ledger = load_ledger(self.ledger_path, legacy_cpp_path=legacy)

        self.assertEqual(ledger.schema_version, LEDGER_SCHEMA_VERSION)
        self.assertEqual(ledger.migrated_records, 1)
        self.assertEqual(ledger.dropped_records, 2)
        self.assertEqual(list(ledger.records), ["codeforces/800/a.cpp"])
        self.assertEqual(ledger.records["codeforces/800/a.cpp"]["language"], "cpp")
        self.assertTrue(ledger.changed)
        self.assertEqual(ledger.legacy_source, legacy)

        ledger.save(self.ledger_path)
        self.assertFalse(legacy.exists())
        saved = json.loads(self.ledger_path.read_text(encoding="utf-8"))
        self.assertEqual(saved["schema_version"], 2)
        self.assertIn("codeforces/800/a.cpp", saved["records"])

    def test_migrated_cpp_record_with_matching_profile_is_reused(self):
        source = "int main() { return 0; }\n"
        self.write("codeforces/800/a.cpp", source)
        context = make_context("cpp")
        legacy = self.root / "data" / "validation" / "cpp-ledger.json"
        legacy.parent.mkdir(parents=True)
        legacy.write_text(
            json.dumps(
                {
                    "schema_version": 1,
                    "records": {
                        "codeforces/800/a.cpp": {
                            "path": "codeforces/800/a.cpp",
                            "sha256": hashlib.sha256(source.encode()).hexdigest(),
                            "platform": "codeforces",
                            "language": "cpp",
                            "submission_id": None,
                            "validation_profile": context.fingerprint,
                            "result": "passed",
                            "validated_at": NOW.isoformat(),
                        }
                    },
                }
            ),
            encoding="utf-8",
        )

        calls = []
        report = run_validation(
            repo_root=self.root,
            ledger_path=self.ledger_path,
            validators={"cpp": counting_context("cpp", calls)},
            now=NOW,
            legacy_ledger_path=legacy,
        )

        self.assertEqual(report.skipped, 1)
        self.assertEqual(calls, [])
        self.assertEqual(report.ledger_migrated, 1)
        self.assertTrue(self.ledger_path.exists())
        self.assertFalse(legacy.exists())

    def test_v2_ledger_round_trip(self):
        self.ledger_path.parent.mkdir(parents=True)
        self.ledger_path.write_text(
            json.dumps(
                {
                    "schema_version": 2,
                    "records": {
                        "submissions/codeforces/1A/1.py": {
                            "path": "submissions/codeforces/1A/1.py",
                            "language": "python",
                            "sha256": "c" * 64,
                            "validation_profile": "p",
                            "result": "passed",
                        }
                    },
                }
            ),
            encoding="utf-8",
        )
        ledger = ValidationLedger.load(self.ledger_path)
        self.assertEqual(len(ledger), 1)
        self.assertFalse(ledger.changed)


class TestConcurrentLedgerMerge(unittest.TestCase):
    def _record(self, path, sha, timestamp):
        return {
            "path": path,
            "sha256": sha,
            "language": "cpp",
            "validation_profile": "profile",
            "result": "passed",
            "validated_at": timestamp,
        }

    def test_merge_keeps_both_sides_and_newest_conflict(self):
        base = {
            "schema_version": 2,
            "records": {"a.cpp": self._record("a.cpp", "1" * 64, "2026-01-01T00:00:00+00:00")},
        }
        run_one = {
            "schema_version": 2,
            "records": {
                **base["records"],
                "b.cpp": self._record("b.cpp", "2" * 64, "2026-01-02T00:00:00+00:00"),
            },
        }
        run_two = {
            "schema_version": 2,
            "records": {
                "a.cpp": self._record("a.cpp", "3" * 64, "2026-01-03T00:00:00+00:00"),
            },
        }

        merged = merge_ledger_documents(run_one, run_two)

        self.assertEqual(set(merged["records"]), {"a.cpp", "b.cpp"})
        self.assertEqual(merged["records"]["a.cpp"]["sha256"], "3" * 64)
        self.assertEqual(merged["records"]["b.cpp"]["sha256"], "2" * 64)

    def test_merge_is_deterministic_on_ties(self):
        left = {
            "schema_version": 2,
            "records": {"a.cpp": self._record("a.cpp", "1" * 64, "2026-01-01T00:00:00+00:00")},
        }
        right = {
            "schema_version": 2,
            "records": {"a.cpp": self._record("a.cpp", "2" * 64, "2026-01-01T00:00:00+00:00")},
        }
        self.assertEqual(merge_ledger_documents(left, right), merge_ledger_documents(right, left))

    def test_merge_migrates_v1_document(self):
        legacy = {
            "schema_version": 1,
            "records": {
                "codeforces/800/a.cpp": {
                    "path": "codeforces/800/a.cpp",
                    "sha256": "a" * 64,
                    "platform": "codeforces",
                    "language": "cpp",
                    "validation_profile": "old",
                    "result": "passed",
                }
            },
        }
        current = {"schema_version": 2, "records": {}}
        merged = merge_ledger_documents(legacy, current)
        self.assertIn("codeforces/800/a.cpp", merged["records"])
        self.assertEqual(merged["schema_version"], 2)

    def test_merge_rejects_malformed_document(self):
        with self.assertRaises(LedgerError):
            merge_ledger_documents({"records": {}}, {"schema_version": 99, "records": {}})


class TestMultiLanguageProfiles(unittest.TestCase):
    def test_profiles_are_language_specific(self):
        cpp = make_profile("cpp")
        python = make_profile("python")
        self.assertNotEqual(cpp["language"], python["language"])
        self.assertEqual(cpp["language"], "cpp")

    def test_implementation_files_are_independent(self):
        repo = Path("/repo")
        cpp_files = implementation_files_for("cpp", repo)
        python_files = implementation_files_for("python", repo)
        java_files = implementation_files_for("java", repo)

        self.assertIn("scripts/validation/cpp.py", cpp_files)
        self.assertNotIn("scripts/validation/python_lang.py", cpp_files)
        self.assertIn("scripts/validation/python_lang.py", python_files)
        self.assertNotIn("scripts/validation/cpp.py", python_files)
        self.assertIn("scripts/validation/java.py", java_files)
        self.assertNotIn("scripts/validation/java.py", cpp_files)

    def test_python_profile_change_does_not_revalidate_cpp(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "submissions").mkdir()
            (root / "submissions/a.cpp").write_text("int a;\n", encoding="utf-8")
            (root / "submissions/b.py").write_text("b = 1\n", encoding="utf-8")
            ledger_path = root / "data/validation/ledger.json"

            first_cpp = []
            first_python = []
            run_validation(
                repo_root=root,
                ledger_path=ledger_path,
                validators={
                    "cpp": counting_context("cpp", first_cpp),
                    "python": counting_context("python", first_python),
                },
                scan_roots=["submissions"],
                now=NOW,
            )
            self.assertEqual(len(first_cpp), 1)
            self.assertEqual(len(first_python), 1)

            second_cpp = []
            second_python = []
            report = run_validation(
                repo_root=root,
                ledger_path=ledger_path,
                validators={
                    "cpp": counting_context("cpp", second_cpp),
                    "python": counting_context(
                        "python", second_python, implementation="python-v2"
                    ),
                },
                changes=[FileChange("M", "submissions/b.py")],
                scan_roots=["submissions"],
                now=NOW,
            )

            self.assertEqual(second_cpp, [])
            self.assertEqual(len(second_python), 1)
            self.assertEqual(report.escalated_languages, ["python"])
            self.assertEqual(report.mode, "changed")

    def test_python_validator_change_does_not_change_cpp_hash(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            files = implementation_files_for("cpp", root)
            for relative in files:
                target = root / relative
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_text("content of %s\n" % relative, encoding="utf-8")
            python_file = root / "scripts/validation/python_lang.py"
            python_file.parent.mkdir(parents=True, exist_ok=True)
            python_file.write_text("python v1\n", encoding="utf-8")

            before = compute_implementation_hash(implementation_files_for("cpp", root))
            python_file.write_text("python v2\n", encoding="utf-8")
            after_python = compute_implementation_hash(implementation_files_for("cpp", root))
            self.assertEqual(before, after_python)

            cpp_file = root / "scripts/validation/cpp.py"
            cpp_file.write_text("cpp v2\n", encoding="utf-8")
            after_cpp = compute_implementation_hash(implementation_files_for("cpp", root))
            self.assertNotEqual(before, after_cpp)


class TestImporterValidationIntegration(MultiLanguageTestCase):
    def _run_import(self, raws, validate_fn=None, dry_run=False):
        return run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=FakeImportClient([raws]),
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=dry_run,
            max_pages=1,
            page_size=100,
            now=NOW,
            validate_fn=validate_fn,
        )

    def _validator(self, contexts):
        def validate(repo_root, manifest_dir):
            return run_validation(
                repo_root=repo_root,
                ledger_path=self.ledger_path,
                validators=contexts,
                scan_roots=["submissions"],
                manifest_dir=manifest_dir,
                now=NOW,
            )

        return validate

    def test_mixed_language_batch_is_validated(self):
        raws = [
            raw_submission(1, "int main() { return 0; }\n", language="GNU C++17"),
            raw_submission(2, "value = 1\n", language="Python 3"),
            raw_submission(3, "class A {}\n", language="Java 21"),
        ]
        contexts = {
            "cpp": make_context("cpp"),
            "python": make_context("python"),
            "java": make_context("java"),
        }

        report = self._run_import(raws, self._validator(contexts))

        self.assertEqual(report.imported, 3)
        self.assertIsNotNone(report.validation_summary)
        self.assertEqual(
            set(report.validation_summary["language_counts"]),
            {"cpp", "python", "java"},
        )
        records = self.records()
        self.assertEqual(
            {record["language"] for record in records.values()},
            {"cpp", "python", "java"},
        )
        manifest = json.loads(
            (self.manifest_dir / "codeforces.json").read_text(encoding="utf-8")
        )
        self.assertEqual(len(manifest["submissions"]), 3)

    def test_failed_language_blocks_import_and_records_nothing(self):
        self.write("submissions/codeforces/1A/existing.cpp", "int x;\n")
        self.run_validation({"cpp": make_context("cpp")}, scan_roots=["submissions"])
        before = self.ledger_path.read_bytes()

        raws = [
            raw_submission(2, "int main() { return 0; }\n", language="GNU C++17"),
            raw_submission(3, "broken(\n", language="Python 3"),
        ]
        contexts = {
            "cpp": make_context("cpp"),
            "python": make_context(
                "python", outcome=CompileResult(success=False, error="boom")
            ),
        }

        with self.assertRaises(ImportValidationError):
            self._run_import(raws, self._validator(contexts))

        self.assertEqual(self.ledger_path.read_bytes(), before)
        self.assertFalse((self.manifest_dir / "codeforces.json").exists())

    def test_unsupported_language_does_not_block_import(self):
        raws = [
            raw_submission(1, "int main() { return 0; }\n", language="GNU C++17"),
            raw_submission(2, "fun main() {}\n", language="Kotlin 1.4"),
        ]
        contexts = {"cpp": make_context("cpp")}

        report = self._run_import(raws, self._validator(contexts))

        self.assertEqual(report.imported, 2)
        self.assertEqual(
            report.validation_summary["unsupported_languages"], {"kotlin": 1}
        )
        records = self.records()
        self.assertEqual(len(records), 1)
        self.assertEqual(
            next(iter(records.values()))["language"], "cpp"
        )

    def test_validation_error_blocks_manifest_creation(self):
        def failing(repo_root, manifest_dir):
            return ValidationReport(failed=1)

        with self.assertRaises(ImportValidationError):
            self._run_import(
                [raw_submission(1, "int main() { return 0; }\n")],
                failing,
            )
        self.assertFalse((self.manifest_dir / "codeforces.json").exists())

    def test_dry_run_does_not_call_validator(self):
        def forbidden(repo_root, manifest_dir):
            raise AssertionError("validator must not run during a dry run")

        report = self._run_import(
            [raw_submission(1, "int main() { return 0; }\n")],
            forbidden,
            dry_run=True,
        )

        self.assertTrue(report.dry_run)
        self.assertIsNone(report.validation_summary)
        self.assertFalse((self.root / "submissions").exists())
        self.assertFalse(self.ledger_path.exists())
        self.assertFalse(self.manifest_dir.exists())


class TestForcedMultiLanguageRevalidation(MultiLanguageTestCase):
    def test_force_revalidates_all_languages(self):
        self.write("submissions/codeforces/1A/1.cpp", "int a;\n")
        self.write("submissions/codeforces/1A/2.py", "a = 1\n")
        contexts = {
            "cpp": make_context("cpp"),
            "python": make_context("python"),
        }
        self.run_validation(contexts, scan_roots=["submissions"])

        report = self.run_validation(contexts, scan_roots=["submissions"], force=True)

        self.assertEqual(report.mode, "forced")
        self.assertEqual(report.validated, 2)
        self.assertEqual(report.revalidated, 2)
        self.assertEqual(report.skipped, 0)
        self.assertEqual(report.language_counts["cpp"]["revalidated"], 1)
        self.assertEqual(report.language_counts["python"]["revalidated"], 1)


if __name__ == "__main__":
    unittest.main()
