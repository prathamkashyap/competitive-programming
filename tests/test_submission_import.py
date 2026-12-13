"""
Unit tests for the cloud-only submission importer.

All network access is mocked and all fixtures are synthetic. These tests never
contact a platform and never introduce real submission source files.
"""

import hashlib
import json
import tempfile
import unittest
import urllib.error
from datetime import datetime, timezone
from pathlib import Path
from unittest.mock import MagicMock

from scripts.import_submissions.codeforces import (
    CodeforcesAPIError,
    CodeforcesClient,
    CodeforcesSourceAccessError,
    RateLimiter,
    has_source,
    is_accepted,
    iter_status_pages,
    parse_submission,
)
from scripts.import_submissions.importer import run_import
from scripts.import_submissions.languages import extension_for_language
from scripts.import_submissions.manifest import (
    ManifestError,
    empty_manifest,
    highest_submission_id,
    is_history_complete,
    load_manifest,
    save_manifest,
    update_sync_state,
)
from scripts.import_submissions.paths import build_submission_path, sanitize_component
from scripts.import_submissions.platforms import (
    CapabilityStatus,
    all_capabilities,
    get_capability,
    render_capability_table,
    require_source_import_supported,
)

NOW = datetime(2026, 1, 2, 3, 4, 5, tzinfo=timezone.utc)
SOURCE_A = "int main() { return 0; }\n"
SOURCE_B = "int main() { return 1; }\n"


def make_raw(
    submission_id,
    verdict="OK",
    source=SOURCE_A,
    language="GNU C++17",
    contest_id=1701,
    index="A",
    created=1704100000,
    title="Synthetic Problem",
):
    raw = {
        "id": submission_id,
        "verdict": verdict,
        "creationTimeSeconds": created,
        "programmingLanguage": language,
        "problem": {"contestId": contest_id, "index": index, "name": title},
    }
    if source is not None:
        raw["source"] = source
    return raw


class FakeResponse:
    def __init__(self, payload):
        self._payload = payload

    def read(self):
        return json.dumps(self._payload).encode("utf-8")

    def __enter__(self):
        return self

    def __exit__(self, *args):
        return False


class FakeClock:
    def __init__(self):
        self.now = 0.0
        self.sleeps = []

    def __call__(self):
        return self.now

    def sleep(self, seconds):
        self.sleeps.append(seconds)
        self.now += seconds


class FakeClient:
    def __init__(self, pages):
        self.pages = pages
        self.calls = []
        self.verified = 0

    def verify_handle(self):
        self.verified += 1
        return "prathamkashyap"

    def fetch_status_page(self, from_index, count=100, include_sources=True):
        self.calls.append((from_index, count))
        index = from_index // count
        if index < len(self.pages):
            return self.pages[index]
        return []


def assert_no_source_fields(testcase, node):
    if isinstance(node, dict):
        for key, value in node.items():
            testcase.assertNotIn(key, {"source", "source_code", "code", "content"})
            assert_no_source_fields(testcase, value)
    elif isinstance(node, list):
        for item in node:
            assert_no_source_fields(testcase, item)


class TestLanguageMapping(unittest.TestCase):
    def test_cpp_variants(self):
        self.assertEqual(extension_for_language("GNU C++17"), ".cpp")
        self.assertEqual(extension_for_language("GNU C++20 (64)"), ".cpp")
        self.assertEqual(extension_for_language("Clang++17 Diagnostics"), ".cpp")
        self.assertEqual(extension_for_language("MS C++ 2017"), ".cpp")

    def test_other_known_languages(self):
        self.assertEqual(extension_for_language("Python 3"), ".py")
        self.assertEqual(extension_for_language("PyPy 3-64"), ".py")
        self.assertEqual(extension_for_language("Java 21"), ".java")
        self.assertEqual(extension_for_language("JavaScript"), ".js")
        self.assertEqual(extension_for_language("C# 10"), ".cs")
        self.assertEqual(extension_for_language("GNU C11"), ".c")
        self.assertEqual(extension_for_language("Rust 1.75.0 (2021)"), ".rs")
        self.assertEqual(extension_for_language("Go"), ".go")

    def test_unknown_and_empty(self):
        self.assertIsNone(extension_for_language("MysteryLang 9000"))
        self.assertIsNone(extension_for_language(""))
        self.assertIsNone(extension_for_language(None))


class TestPathSanitization(unittest.TestCase):
    def test_traversal_is_neutralized(self):
        component = sanitize_component("../../etc/passwd")
        self.assertNotIn("/", component)
        self.assertNotIn("..", component)

    def test_generated_path_stays_in_archive(self):
        path = build_submission_path(
            "codeforces", "../../../tmp/evil", "12", ".cpp", Path("/repo")
        )
        self.assertTrue(path.resolve().is_relative_to(Path("/repo/submissions").resolve()))
        self.assertEqual(path.name, "12.cpp")

    def test_platform_and_problem_are_sanitized(self):
        path = build_submission_path("code forces", "1701/C", "99", ".py", Path("."))
        self.assertEqual(path.parts[1], "code-forces")
        self.assertEqual(path.parts[2], "1701-C")
        self.assertEqual(path.name, "99.py")

    def test_invalid_extension_rejected(self):
        with self.assertRaises(ValueError):
            build_submission_path("codeforces", "1A", "1", "../cpp", Path("."))
        with self.assertRaises(ValueError):
            build_submission_path("codeforces", "1A", "1", "", Path("."))

    def test_component_length_is_bounded(self):
        component = sanitize_component("x" * 500)
        self.assertLessEqual(len(component), 80)


class TestCodeforcesParsing(unittest.TestCase):
    def test_full_metadata(self):
        raw = make_raw(123456, source=SOURCE_A)
        parsed = parse_submission(raw, "prathamkashyap", NOW.isoformat(), Path("/repo"))

        self.assertEqual(parsed.submission_id, "123456")
        self.assertIsNone(parsed.skip_reason)
        meta = parsed.metadata
        self.assertEqual(meta.platform, "codeforces")
        self.assertEqual(meta.account_handle, "prathamkashyap")
        self.assertEqual(meta.problem_id, "1701A")
        self.assertEqual(meta.problem_title, "Synthetic Problem")
        self.assertEqual(meta.language, "GNU C++17")
        self.assertEqual(meta.verdict, "OK")
        self.assertEqual(meta.source_path, "submissions/codeforces/1701A/123456.cpp")
        self.assertEqual(
            meta.source_sha256, hashlib.sha256(SOURCE_A.encode("utf-8")).hexdigest()
        )
        self.assertEqual(meta.import_method, "codeforces.api.user_status.include_sources")
        self.assertEqual(meta.retrieved_at, NOW.isoformat())
        self.assertEqual(meta.problem_url, "https://codeforces.com/problemset/problem/1701/A")
        self.assertEqual(meta.submission_url, "https://codeforces.com/contest/1701/submission/123456")
        self.assertIsNotNone(meta.submitted_at)

    def test_source_is_redacted_from_representation(self):
        parsed = parse_submission(make_raw(1), "u", NOW.isoformat(), Path("/repo"))
        self.assertNotIn(SOURCE_A, repr(parsed))
        self.assertNotIn(SOURCE_A, str(parsed.metadata.to_dict()))

    def test_gym_urls(self):
        raw = make_raw(7, contest_id=100001, index="B")
        parsed = parse_submission(raw, "u", NOW.isoformat(), Path("/repo"))
        self.assertEqual(
            parsed.metadata.problem_url,
            "https://codeforces.com/gym/100001/problem/B",
        )
        self.assertEqual(
            parsed.metadata.submission_url,
            "https://codeforces.com/gym/100001/submission/7",
        )

    def test_missing_source(self):
        for source in (None, ""):
            parsed = parse_submission(
                make_raw(1, source=source), "u", NOW.isoformat(), Path("/repo")
            )
            self.assertEqual(parsed.skip_reason, "missing_source")
            self.assertIsNone(parsed.metadata)

    def test_unsupported_language(self):
        parsed = parse_submission(
            make_raw(1, language="MysteryLang 9000"), "u", NOW.isoformat(), Path("/repo")
        )
        self.assertEqual(parsed.skip_reason, "unsupported_language")

    def test_missing_problem_id(self):
        raw = make_raw(1)
        raw["problem"] = {}
        parsed = parse_submission(raw, "u", NOW.isoformat(), Path("/repo"))
        self.assertEqual(parsed.skip_reason, "missing_problem_id")

    def test_invalid_submission_id(self):
        raw = make_raw(1)
        raw["id"] = None
        parsed = parse_submission(raw, "u", NOW.isoformat(), Path("/repo"))
        self.assertEqual(parsed.skip_reason, "invalid_submission_id")

    def test_verdict_filtering(self):
        self.assertTrue(is_accepted({"verdict": "OK"}))
        self.assertFalse(is_accepted({"verdict": "WRONG_ANSWER"}))
        self.assertFalse(is_accepted({"verdict": "COMPILATION_ERROR"}))
        self.assertFalse(is_accepted({"verdict": "TIME_LIMIT_EXCEEDED"}))
        self.assertFalse(is_accepted({"verdict": "ok"}))
        self.assertFalse(is_accepted({}))

    def test_has_source(self):
        self.assertTrue(has_source({"source": "x"}))
        self.assertFalse(has_source({"source": ""}))
        self.assertFalse(has_source({}))


class TestRateLimitAndRetries(unittest.TestCase):
    def test_rate_limiter_enforces_two_seconds(self):
        clock = FakeClock()
        limiter = RateLimiter(2.0, sleep=clock.sleep, clock=clock)
        limiter.wait()
        self.assertEqual(clock.sleeps, [])
        limiter.wait()
        self.assertEqual(clock.sleeps, [2.0])

    def test_retries_rate_limited_http_error(self):
        clock = FakeClock()
        opener = MagicMock()
        opener.side_effect = [
            urllib.error.HTTPError("https://codeforces.com/api", 429, "Too Many Requests", {}, None),
            FakeResponse({"status": "OK", "result": []}),
        ]
        client = CodeforcesClient(
            "u",
            opener=opener,
            sleep=clock.sleep,
            clock=clock,
            max_retries=2,
            initial_backoff=1.0,
        )
        self.assertEqual(client.fetch_status_page(0, 10), [])
        self.assertEqual(opener.call_count, 2)
        self.assertGreaterEqual(sum(clock.sleeps), 2.0)

    def test_retries_network_error(self):
        clock = FakeClock()
        opener = MagicMock()
        opener.side_effect = [
            urllib.error.URLError("connection refused"),
            FakeResponse({"status": "OK", "result": []}),
        ]
        client = CodeforcesClient(
            "u",
            opener=opener,
            sleep=clock.sleep,
            clock=clock,
            max_retries=1,
            initial_backoff=1.0,
        )
        self.assertEqual(client.fetch_status_page(0, 10), [])
        self.assertEqual(opener.call_count, 2)

    def test_non_retryable_http_error(self):
        clock = FakeClock()
        opener = MagicMock()
        error = urllib.error.HTTPError(
            "https://codeforces.com/api", 403, "Forbidden", {}, None
        )
        opener.side_effect = error
        client = CodeforcesClient(
            "u", opener=opener, sleep=clock.sleep, clock=clock, max_retries=3
        )
        with self.assertRaises(CodeforcesAPIError):
            client.fetch_status_page(0, 10)
        error.close()
        self.assertEqual(opener.call_count, 1)

    def test_retries_api_level_rate_limit(self):
        clock = FakeClock()
        opener = MagicMock()
        opener.side_effect = [
            FakeResponse({"status": "FAILED", "comment": "Call limit exceeded"}),
            FakeResponse({"status": "OK", "result": []}),
        ]
        client = CodeforcesClient(
            "u",
            opener=opener,
            sleep=clock.sleep,
            clock=clock,
            max_retries=1,
            initial_backoff=1.0,
        )
        self.assertEqual(client.fetch_status_page(0, 10), [])
        self.assertEqual(opener.call_count, 2)

    def test_failed_api_status(self):
        opener = MagicMock(
            return_value=FakeResponse(
                {"status": "FAILED", "comment": "handles: User not found"}
            )
        )
        client = CodeforcesClient("u", opener=opener, sleep=lambda _: None, clock=lambda: 0.0)
        with self.assertRaises(CodeforcesAPIError) as caught:
            client.fetch_status_page(0, 10)
        self.assertIn("User not found", str(caught.exception))

    def test_unauthorized_source_response(self):
        opener = MagicMock(
            return_value=FakeResponse(
                {"status": "FAILED", "comment": "You have no access to sources"}
            )
        )
        client = CodeforcesClient("u", opener=opener, sleep=lambda _: None, clock=lambda: 0.0)
        with self.assertRaises(CodeforcesSourceAccessError):
            client.fetch_status_page(0, 10)


class TestPagination(unittest.TestCase):
    def test_pages_advance_by_position(self):
        client = FakeClient(
            [
                [make_raw(5), make_raw(4)],
                [make_raw(3), make_raw(2)],
                [make_raw(1)],
            ]
        )
        pages = list(iter_status_pages(client, page_size=2))
        self.assertEqual([offset for offset, _ in pages], [0, 2, 4])
        self.assertEqual(client.calls, [(0, 2), (2, 2), (4, 2)])

    def test_max_pages_limits_retrieval(self):
        client = FakeClient([[make_raw(5), make_raw(4)], [make_raw(3), make_raw(2)]])
        pages = list(iter_status_pages(client, max_pages=2, page_size=2))
        self.assertEqual(len(pages), 2)
        self.assertEqual(client.calls, [(0, 2), (2, 2)])

    def test_max_pages_zero_means_no_limit(self):
        client = FakeClient([[make_raw(5), make_raw(4)], [make_raw(3)]])
        pages = list(iter_status_pages(client, max_pages=0, page_size=2))
        self.assertEqual(len(pages), 2)

    def test_incremental_stops_after_checkpoint_page(self):
        client = FakeClient(
            [
                [make_raw(10), make_raw(9)],
                [make_raw(8), make_raw(6)],
                [make_raw(4), make_raw(3)],
            ]
        )
        pages = list(iter_status_pages(client, page_size=2, stop_at_submission_id=7))
        self.assertEqual(len(pages), 3)
        self.assertEqual(client.calls, [(0, 2), (2, 2), (4, 2)])

    def test_no_checkpoint_scans_all(self):
        client = FakeClient([[make_raw(10), make_raw(9)], [make_raw(8)]])
        pages = list(iter_status_pages(client, page_size=2))
        self.assertEqual(len(pages), 2)


class TestImportRun(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.manifest_dir = self.root / "data" / "submissions"

    def tearDown(self):
        self._tmp.cleanup()

    def _run(self, pages, dry_run=False, max_pages=1, page_size=100, full=False):
        client = FakeClient(pages)
        report = run_import(
            platform="codeforces",
            handle="prathamkashyap",
            client=client,
            repo_root=self.root,
            manifest_dir=self.manifest_dir,
            dry_run=dry_run,
            max_pages=max_pages,
            page_size=page_size,
            full_rescan=full,
            now=NOW,
        )
        return client, report

    def _manifest(self):
        return load_manifest(self.manifest_dir / "codeforces.json", "codeforces")

    def test_dry_run_writes_nothing(self):
        pages = [[make_raw(1, source=SOURCE_A), make_raw(2, source=SOURCE_B), make_raw(3, verdict="WRONG_ANSWER")]]
        _, report = self._run(pages, dry_run=True)
        self.assertTrue(report.dry_run)
        self.assertEqual(report.accepted, 2)
        self.assertEqual(report.rejected, 1)
        self.assertEqual(report.importable, 2)
        self.assertEqual(report.imported, 0)
        self.assertFalse((self.root / "submissions").exists())
        self.assertFalse(self.manifest_dir.exists())

    def test_real_import_writes_files_and_manifest(self):
        pages = [[make_raw(1, source=SOURCE_A), make_raw(2, source=SOURCE_B, index="B"), make_raw(3, verdict="TIME_LIMIT_EXCEEDED")]]
        _, report = self._run(pages)

        file_a = self.root / "submissions/codeforces/1701A/1.cpp"
        file_b = self.root / "submissions/codeforces/1701B/2.cpp"
        self.assertEqual(file_a.read_text(), SOURCE_A)
        self.assertEqual(file_b.read_text(), SOURCE_B)
        self.assertEqual(report.imported, 2)

        manifest = self._manifest()
        self.assertEqual(len(manifest["submissions"]), 2)
        self.assertEqual(highest_submission_id(manifest), 2)
        self.assertTrue(is_history_complete(manifest))
        assert_no_source_fields(self, manifest)
        self.assertNotIn(SOURCE_A, json.dumps(manifest))

    def test_multiple_accepted_for_same_problem(self):
        pages = [[make_raw(11, source=SOURCE_A), make_raw(12, source=SOURCE_B)]]
        self._run(pages)
        problem_dir = self.root / "submissions/codeforces/1701A"
        self.assertEqual(sorted(path.name for path in problem_dir.iterdir()), ["11.cpp", "12.cpp"])

    def test_dedup_existing_and_duplicate_ids(self):
        self._run([[make_raw(1)]])
        _, report = self._run([[make_raw(1), make_raw(2), make_raw(2)]])
        self.assertEqual(report.existing, 1)
        self.assertEqual(report.duplicates, 1)
        self.assertEqual(report.imported, 1)
        self.assertEqual(len(self._manifest()["submissions"]), 2)

    def test_missing_source_is_counted_not_fabricated(self):
        pages = [[
            make_raw(1, source=None),
            make_raw(2, source=""),
            make_raw(3, source=SOURCE_A),
        ]]
        _, report = self._run(pages)
        self.assertEqual(report.missing_source, 2)
        self.assertEqual(report.imported, 1)
        self.assertFalse((self.root / "submissions/codeforces/1701A/1.cpp").exists())
        self.assertTrue((self.root / "submissions/codeforces/1701A/3.cpp").exists())

    def test_unsupported_language_is_counted(self):
        pages = [[make_raw(1, language="MysteryLang 9000")]]
        _, report = self._run(pages)
        self.assertEqual(report.unsupported_language, 1)
        self.assertEqual(report.imported, 0)
        self.assertFalse((self.root / "submissions").exists())

    def test_existing_file_collision_is_protected(self):
        target = self.root / "submissions/codeforces/1701A/9.cpp"
        target.parent.mkdir(parents=True)
        target.write_text("different content\n")

        _, report = self._run([[make_raw(9, source=SOURCE_A)]])
        self.assertEqual(report.collisions, 1)
        self.assertEqual(target.read_text(), "different content\n")
        manifest = self._manifest()
        self.assertEqual(manifest["submissions"], [])

    def test_identical_existing_file_is_adopted(self):
        target = self.root / "submissions/codeforces/1701A/9.cpp"
        target.parent.mkdir(parents=True)
        target.write_text(SOURCE_A)

        _, report = self._run([[make_raw(9, source=SOURCE_A)]])
        self.assertEqual(report.existing, 1)
        self.assertEqual(target.read_text(), SOURCE_A)
        manifest = self._manifest()
        self.assertEqual(len(manifest["submissions"]), 1)
        self.assertEqual(manifest["submissions"][0]["submission_id"], "9")

    def test_unauthorized_source_response_aborts_before_writes(self):
        pages = [[make_raw(1, source=None), make_raw(2, source=None)]]
        with self.assertRaises(CodeforcesSourceAccessError):
            self._run(pages)
        self.assertFalse((self.root / "submissions").exists())
        self.assertFalse(self.manifest_dir.exists())

    def test_incremental_checkpoint(self):
        self._run(
            [[make_raw(10), make_raw(9)], [make_raw(8), make_raw(7)]],
            max_pages=0,
            page_size=2,
        )
        client, report = self._run(
            [[make_raw(11), make_raw(10)], [make_raw(9), make_raw(8)], [make_raw(7)]],
            max_pages=0,
            page_size=2,
        )
        self.assertEqual(report.mode, "incremental")
        self.assertEqual(report.imported, 1)
        self.assertEqual(client.calls, [(0, 2), (2, 2)])
        self.assertEqual(highest_submission_id(self._manifest()), 11)

    def test_incomplete_history_forces_full_scan(self):
        manifest = empty_manifest("codeforces", "prathamkashyap", NOW)
        manifest = update_sync_state(manifest, checkpoint=10, history_complete=False, now=NOW)
        save_manifest(manifest, self.manifest_dir / "codeforces.json")

        client, report = self._run(
            [[make_raw(11), make_raw(10)], [make_raw(9)]],
            max_pages=0,
            page_size=2,
        )
        self.assertEqual(report.mode, "full")
        self.assertEqual(client.calls, [(0, 2), (2, 2)])
        self.assertTrue(is_history_complete(self._manifest()))

    def test_max_pages_records_partial_history(self):
        pages = [[make_raw(10), make_raw(9)], [make_raw(8), make_raw(7)]]
        _, report = self._run(pages, max_pages=1, page_size=2)
        self.assertFalse(report.reached_history_end)
        manifest = self._manifest()
        self.assertFalse(is_history_complete(manifest))
        self.assertEqual(highest_submission_id(manifest), 10)

        _, second = self._run(pages, max_pages=0, page_size=2)
        self.assertEqual(second.mode, "full")
        self.assertTrue(is_history_complete(self._manifest()))
        self.assertEqual(highest_submission_id(self._manifest()), 10)
        self.assertEqual(second.imported, 2)

    def test_no_manifest_rewrite_when_nothing_changed(self):
        self._run([[make_raw(2), make_raw(1)]])
        manifest_path = self.manifest_dir / "codeforces.json"
        before = manifest_path.read_bytes()

        _, report = self._run([[make_raw(2), make_raw(1)]], max_pages=0, page_size=2)
        self.assertEqual(report.imported, 0)
        self.assertEqual(manifest_path.read_bytes(), before)

    def test_report_never_contains_source(self):
        _, report = self._run([[make_raw(1, source=SOURCE_A)]], dry_run=True)
        self.assertNotIn(SOURCE_A, json.dumps(report.to_dict()))
        self.assertNotIn(SOURCE_A, "\n".join(report.summary_lines()))


class TestManifestStorage(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def test_refuses_source_fields(self):
        manifest = empty_manifest("codeforces", "u", NOW)
        manifest["submissions"] = [{"submission_id": "1", "source": "secret"}]
        with self.assertRaises(ManifestError):
            save_manifest(manifest, self.root / "codeforces.json")

    def test_platform_mismatch(self):
        manifest = empty_manifest("codeforces", "u", NOW)
        save_manifest(manifest, self.root / "codeforces.json")
        with self.assertRaises(ManifestError):
            load_manifest(self.root / "codeforces.json", "codechef")

    def test_manifest_is_deterministic(self):
        manifest = empty_manifest("codeforces", "u", NOW)
        path_a = self.root / "a.json"
        path_b = self.root / "b.json"
        save_manifest(manifest, path_a)
        save_manifest(manifest, path_b)
        self.assertEqual(path_a.read_bytes(), path_b.read_bytes())


class TestCapabilities(unittest.TestCase):
    def test_all_eight_platforms_registered(self):
        capabilities = all_capabilities()
        self.assertEqual(len(capabilities), 8)
        self.assertEqual(
            {item.platform for item in capabilities},
            {
                "leetcode",
                "codeforces",
                "codechef",
                "hackerrank",
                "hackerearth",
                "geeksforgeeks",
                "atcoder",
                "cses",
            },
        )

    def test_initial_states(self):
        self.assertTrue(get_capability("codeforces").implemented)
        for platform in (
            "leetcode",
            "codechef",
            "hackerrank",
            "hackerearth",
            "geeksforgeeks",
        ):
            self.assertEqual(
                get_capability(platform).status,
                CapabilityStatus.BLOCKED_PENDING_VERIFICATION,
            )
        self.assertEqual(
            get_capability("atcoder").status, CapabilityStatus.POLICY_REVIEW_REQUIRED
        )
        self.assertEqual(
            get_capability("cses").status, CapabilityStatus.CONFIGURATION_REQUIRED
        )

    def test_unknown_platform_reports_not_implemented(self):
        self.assertEqual(get_capability("unknown").report_label, "not implemented")

    def test_require_supported_platform(self):
        self.assertTrue(require_source_import_supported("codeforces").implemented)
        with self.assertRaises(ValueError) as caught:
            require_source_import_supported("atcoder")
        self.assertIn("blocked pending policy review", str(caught.exception))

    def test_capability_table_lists_all_platforms(self):
        table = "\n".join(render_capability_table())
        for platform in ("codeforces", "leetcode", "atcoder", "cses"):
            self.assertIn(platform, table)
        self.assertIn("blocked pending verification", table)


if __name__ == "__main__":
    unittest.main()
