"""
Synthetic tests for README generation, statistics presentation and
external-statistics output validation.

No network access and no external platform is contacted.
"""

import json
import tempfile
import unittest
from datetime import datetime, timedelta, timezone
from pathlib import Path
from unittest.mock import patch

from scripts.external_stats.external_stats import (
    EXTERNAL_STATS_END,
    EXTERNAL_STATS_START,
    fetch_all_external_stats,
    generate_external_stats_json,
    generate_external_stats_markdown,
    has_usable_results,
    update_readme_external_stats,
    validate_generated_outputs,
)
from scripts.external_stats.models import PlatformStats, RetrievalStatus
from scripts.external_stats.snapshot_loader import get_snapshot_stats

NOW = datetime(2026, 12, 13, 12, 0, tzinfo=timezone.utc)
REPO_ROOT = Path(__file__).resolve().parent.parent
BADGES = (
    "codeforces-rating.svg",
    "leetcode-solved.svg",
    "codechef-rating.svg",
    "hackerrank-solved.svg",
    "hackerearth-solved.svg",
    "geeksforgeeks-solved.svg",
    "repo-solutions.svg",
)


def make_stats(
    platform="Codeforces",
    source_type="live",
    status=RetrievalStatus.SUCCESS,
    metrics=None,
    retrieved_at="2026-11-17T12:55:55+00:00",
    retrieval_method="api",
    source="official_api",
    username="prathamkashyap",
    profile_url="https://example.test/profile",
    error=None,
):
    return PlatformStats(
        platform=platform,
        username=username,
        profile_url=profile_url,
        metrics=metrics if metrics is not None else {"solved": 10},
        source=source,
        source_type=source_type,
        retrieval_method=retrieval_method,
        retrieved_at=retrieved_at,
        status=status,
        error=error,
    )


def sample_results():
    return [
        make_stats(platform="Codeforces", metrics={"rating": 900, "solved": 12}),
        make_stats(
            platform="LeetCode",
            source_type="screenshot_snapshot",
            retrieved_at="2026-10-07",
            retrieval_method="screenshot_snapshot",
            source="screenshot_snapshot",
            metrics={"solved": 522},
        ),
        make_stats(
            platform="HackerEarth",
            status=RetrievalStatus.FAILED,
            metrics={},
            error="HTTP 404",
        ),
    ]


class TestSnapshotTimestamps(unittest.TestCase):
    def test_snapshot_keeps_its_capture_date(self):
        first = get_snapshot_stats(
            "leetcode", "prathamkashyap", "https://leetcode.com/u/prathamkashyap/"
        )
        second = get_snapshot_stats(
            "leetcode", "prathamkashyap", "https://leetcode.com/u/prathamkashyap/"
        )
        self.assertIsNotNone(first)
        self.assertEqual(first.retrieved_at, "2026-10-07")
        self.assertEqual(first.retrieved_at, second.retrieved_at)
        self.assertEqual(first.source_type, "screenshot_snapshot")


class TestMarkdownReport(unittest.TestCase):
    def test_report_separates_run_time_from_platform_times(self):
        results = sample_results()
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "external-stats.md"
            generate_external_stats_markdown(results, path, now=NOW)
            text = path.read_text(encoding="utf-8")

        self.assertIn("Generated at (workflow/report time): %s" % NOW.isoformat(), text)
        for stats in results:
            if stats.retrieved_at:
                self.assertIn(stats.retrieved_at, text)
        self.assertIn("`success`", text)
        self.assertIn("`failed`", text)
        self.assertIn("`snapshot`", text)
        self.assertNotIn("`fresh`", text)
        self.assertNotIn("`aging`", text)
        self.assertNotIn("`stale`", text)
        self.assertNotIn("![", text)
        self.assertEqual(text.count(NOW.isoformat()), 1)

    def test_json_preserves_platform_timestamps(self):
        results = sample_results()
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "external-stats.json"
            generate_external_stats_json(results, path)
            data = json.loads(path.read_text(encoding="utf-8"))

        self.assertEqual(data[0]["retrieved_at"], results[0].retrieved_at)
        self.assertNotIn("freshness", data[0])


class TestOutputValidation(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def test_missing_files_fail(self):
        with self.assertRaises(ValueError):
            validate_generated_outputs(self.root)

    def test_corrupted_json_fails(self):
        (self.root / "external-stats.json").write_text("{not json", encoding="utf-8")
        (self.root / "external-stats.md").write_text("report", encoding="utf-8")
        with self.assertRaises(ValueError):
            validate_generated_outputs(self.root)

    def test_empty_list_fails(self):
        (self.root / "external-stats.json").write_text("[]", encoding="utf-8")
        (self.root / "external-stats.md").write_text("report", encoding="utf-8")
        with self.assertRaises(ValueError):
            validate_generated_outputs(self.root)

    def test_valid_output_passes(self):
        results = sample_results()
        generate_external_stats_json(results, self.root / "external-stats.json")
        (self.root / "external-stats.md").write_text("report", encoding="utf-8")
        self.assertEqual(
            validate_generated_outputs(self.root)["platforms"], len(results)
        )


class TestUsableResults(unittest.TestCase):
    def test_all_failed_is_not_usable(self):
        self.assertFalse(
            has_usable_results(
                [make_stats(status=RetrievalStatus.FAILED, metrics={})]
            )
        )

    def test_one_success_is_usable(self):
        self.assertTrue(
            has_usable_results(
                [
                    make_stats(status=RetrievalStatus.FAILED, metrics={}),
                    make_stats(metrics={"solved": 1}),
                ]
            )
        )

    def test_snapshot_counts_as_usable(self):
        self.assertTrue(
            has_usable_results(
                [make_stats(source_type="screenshot_snapshot", metrics={"solved": 1})]
            )
        )

    def test_empty_is_not_usable(self):
        self.assertFalse(has_usable_results([]))


class TestProviderFailureIsolation(unittest.TestCase):
    def test_all_providers_succeed(self):
        cf = make_stats(platform="Codeforces", metrics={"solved": 1})
        lc = make_stats(platform="LeetCode", metrics={"solved": 2})

        with patch(
            "scripts.external_stats.external_stats.get_profile_info",
            return_value={
                "codeforces": {"username": "u", "profile_url": "https://example.test/cf"},
                "leetcode": {"username": "u", "profile_url": "https://example.test/lc"},
            },
        ), patch.dict(
            "scripts.external_stats.external_stats.PROVIDERS",
            {"codeforces": lambda u, p: cf, "leetcode": lambda u, p: lc},
        ):
            results = fetch_all_external_stats(Path("/fake"))

        self.assertEqual({item.platform for item in results}, {"Codeforces", "LeetCode"})
        self.assertTrue(all(item.status == RetrievalStatus.SUCCESS for item in results))

    def test_one_provider_failure_does_not_stop_others(self):
        good = make_stats(platform="Codeforces", metrics={"solved": 1})

        def failing(username, profile_url):
            raise RuntimeError("provider exploded")

        with patch(
            "scripts.external_stats.external_stats.get_profile_info",
            return_value={
                "codeforces": {
                    "username": "u",
                    "profile_url": "https://example.test/cf",
                },
                "leetcode": {
                    "username": "u",
                    "profile_url": "https://example.test/lc",
                },
            },
        ), patch.dict(
            "scripts.external_stats.external_stats.PROVIDERS",
            {"codeforces": lambda u, p: good, "leetcode": failing},
        ), patch(
            "scripts.external_stats.external_stats.get_snapshot_stats",
            return_value=None,
        ):
            results = fetch_all_external_stats(Path("/fake"))

        self.assertEqual(len(results), 2)
        by_platform = {item.platform.lower(): item for item in results}
        self.assertEqual(by_platform["codeforces"].status, RetrievalStatus.SUCCESS)
        self.assertEqual(by_platform["leetcode"].status, RetrievalStatus.FAILED)


class TestReadmeUpdater(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.readme = self.root / "README.md"
        self.readme.write_text(
            (REPO_ROOT / "README.md").read_text(encoding="utf-8"),
            encoding="utf-8",
        )

    def tearDown(self):
        self._tmp.cleanup()

    def _outside(self, text):
        start = text.index(EXTERNAL_STATS_START)
        end = text.index(EXTERNAL_STATS_END) + len(EXTERNAL_STATS_END)
        return text[:start], text[end:]

    def test_each_badge_appears_once(self):
        update_readme_external_stats(sample_results(), self.readme)
        text = self.readme.read_text(encoding="utf-8")
        for badge in BADGES:
            self.assertEqual(text.count(badge), 1, badge)
        self.assertNotIn("[image]", text.lower())

    def test_badge_links_point_to_the_right_destinations(self):
        text = (REPO_ROOT / "README.md").read_text(encoding="utf-8")
        links = {
            "leetcode-solved.svg": "https://leetcode.com/u/prathamkashyap/",
            "codeforces-rating.svg": "https://codeforces.com/profile/prathamkashyap",
            "codechef-rating.svg": "https://www.codechef.com/users/prathamkashyap",
            "hackerrank-solved.svg": "https://www.hackerrank.com/profile/prathamkashyap",
            "hackerearth-solved.svg": "https://www.hackerearth.com/@prathamkashyap/",
            "geeksforgeeks-solved.svg": "https://www.geeksforgeeks.org/profile/prathamkashyap",
            "repo-solutions.svg": "docs/generated/stats.md",
        }
        for badge, target in links.items():
            if badge == "repo-solutions.svg":
                self.assertRegex(
                    text,
                    r'<a href="docs/generated/stats\.md"><img src="[^"]*repo-solutions\.svg"',
                )
                continue
            pattern = r"\[!\[[^\]]*\]\([^)]*" + badge.replace(".", "\\.") + r"\)\]\(" + target.replace(".", "\\.") + r"\)"
            self.assertRegex(text, pattern, badge)

    def test_generated_external_statistics_heading_is_h2(self):
        update_readme_external_stats(sample_results(), self.readme)
        text = self.readme.read_text(encoding="utf-8")
        self.assertIn("## External Platform Statistics", text)
        self.assertNotIn("### External Platform Statistics", text)

    def test_repeated_updates_are_idempotent(self):
        update_readme_external_stats(sample_results(), self.readme)
        first = self.readme.read_text(encoding="utf-8")
        update_readme_external_stats(sample_results(), self.readme)
        second = self.readme.read_text(encoding="utf-8")
        self.assertEqual(first, second)

    def test_only_the_generated_section_changes(self):
        before = self.readme.read_text(encoding="utf-8")
        update_readme_external_stats(sample_results(), self.readme)
        after = self.readme.read_text(encoding="utf-8")
        self.assertEqual(self._outside(before), self._outside(after))
        self.assertNotEqual(self._outside(before)[1], "")

    def test_manual_sections_remain(self):
        before = self.readme.read_text(encoding="utf-8")
        update_readme_external_stats(sample_results(), self.readme)
        after = self.readme.read_text(encoding="utf-8")
        for heading in (
            "## Repository Overview",
            "## Submission Synchronization",
            "## Incremental Validation",
            "## Automation and Workflows",
        ):
            self.assertIn(heading, before)
            self.assertIn(heading, after)

    def test_generated_section_contains_no_badge_images(self):
        update_readme_external_stats(sample_results(), self.readme)
        text = self.readme.read_text(encoding="utf-8")
        start = text.index(EXTERNAL_STATS_START)
        end = text.index(EXTERNAL_STATS_END)
        self.assertNotIn(".svg", text[start:end])

    def test_missing_markers_fail_without_writing(self):
        original = "# Project\n\nNo markers here.\n"
        self.readme.write_text(original, encoding="utf-8")
        with self.assertRaises(ValueError):
            update_readme_external_stats(sample_results(), self.readme)
        self.assertEqual(self.readme.read_text(encoding="utf-8"), original)

    def test_duplicate_markers_fail_without_writing(self):
        original = (
            "# Project\n"
            + EXTERNAL_STATS_START
            + "\none\n"
            + EXTERNAL_STATS_START
            + "\ntwo\n"
            + EXTERNAL_STATS_END
            + "\n"
        )
        self.readme.write_text(original, encoding="utf-8")
        with self.assertRaises(ValueError):
            update_readme_external_stats(sample_results(), self.readme)
        self.assertEqual(self.readme.read_text(encoding="utf-8"), original)

    def test_legacy_layout_is_upgraded_with_markers(self):
        self.readme.write_text(
            "### External Platform Statistics\n\nold\n\n## Automation\n",
            encoding="utf-8",
        )
        update_readme_external_stats(sample_results(), self.readme)
        text = self.readme.read_text(encoding="utf-8")
        self.assertEqual(text.count(EXTERNAL_STATS_START), 1)
        self.assertEqual(text.count(EXTERNAL_STATS_END), 1)
        self.assertIn("## Automation", text)


class TestPlatformRegistryCleanup(unittest.TestCase):
    def test_registries_cover_exactly_the_six_platforms(self):
        from scripts.external_stats.discovery import PLATFORM_PATTERNS
        from scripts.external_stats.external_stats import PROVIDERS
        from scripts.generate_stats import PLATFORM_DIRS as STATS_PLATFORM_DIRS
        from scripts.import_submissions.platforms import PLATFORM_ORDER
        from scripts.validation.discovery import (
            PLATFORM_DIRS as VALIDATION_PLATFORM_DIRS,
        )

        expected = {
            "leetcode",
            "codeforces",
            "codechef",
            "hackerrank",
            "hackerearth",
            "geeksforgeeks",
        }
        self.assertEqual(set(PROVIDERS), expected)
        self.assertEqual(set(PLATFORM_PATTERNS), expected)
        self.assertEqual(set(PLATFORM_ORDER), expected)
        self.assertEqual(STATS_PLATFORM_DIRS, expected)
        self.assertEqual(VALIDATION_PLATFORM_DIRS, expected)


class TestClassificationRemoval(unittest.TestCase):
    def test_no_freshness_api_remains(self):
        import importlib.util

        from scripts.external_stats.models import PlatformStats

        self.assertFalse(hasattr(PlatformStats, "freshness"))
        self.assertIsNone(importlib.util.find_spec("scripts.external_stats.freshness"))

    def test_generated_markdown_has_no_age_labels(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "external-stats.md"
            generate_external_stats_markdown(sample_results(), path, now=NOW)
            text = path.read_text(encoding="utf-8")
        for label in ("`fresh`", "`aging`", "`stale`"):
            self.assertNotIn(label, text)


class TestStaticWorkflowAndDashboardChecks(unittest.TestCase):
    def test_stats_workflow_no_longer_masks_failures(self):
        text = (
            REPO_ROOT / ".github/workflows/update-external-stats.yml"
        ).read_text(encoding="utf-8")
        self.assertNotIn("continue-on-error", text)
        self.assertIn("validate_generated_outputs", text)
        self.assertIn("GITHUB_STEP_SUMMARY", text)
        self.assertIn("profile_visuals", text)
        self.assertIn("--validate", text)

    def test_readme_main_sections_use_h2(self):
        text = (REPO_ROOT / "README.md").read_text(encoding="utf-8")
        self.assertIn("## External Platform Statistics", text)
        self.assertIn("## Topic & Skill Mastery", text)

    def test_stats_workflow_schedule_is_midnight_ist(self):
        text = (
            REPO_ROOT / ".github/workflows/update-external-stats.yml"
        ).read_text(encoding="utf-8")
        self.assertIn("cron: '0 0 * * *'", text)
        self.assertIn("timezone: 'Asia/Kolkata'", text)
        self.assertIn("workflow_dispatch:", text)

    def test_readme_references_seven_individual_figures(self):
        text = (REPO_ROOT / "README.md").read_text(encoding="utf-8")
        for name in (
            "leetcode", "codeforces", "codechef",
            "hackerrank", "hackerearth", "geeksforgeeks",
        ):
            self.assertEqual(
                text.count("docs/generated/platforms/%s.svg" % name), 1, name
            )
        self.assertEqual(text.count("docs/generated/topic-skill-mastery.svg"), 1)

    def test_dashboard_stats_rendering_uses_safe_dom(self):
        text = (REPO_ROOT / "docs/dashboard/app.js").read_text(encoding="utf-8")
        self.assertNotIn("classifyFreshness", text)
        self.assertNotIn("freshness-badge", text)
        self.assertIn("retrieved_at", text)
        start = text.index("function renderStats()")
        end = text.index("function renderProblems()")
        stats_block = text[start:end]
        self.assertNotIn("innerHTML", stats_block)
        self.assertIn("appendText", stats_block)
        self.assertIn("element.textContent = text", text)


if __name__ == "__main__":
    unittest.main()
