"""
Synthetic tests for the premium six-platform visual system, the topic mastery
chart, and LeetCode topic-count enrichment.

No network access, screenshots or real platform data are used.
"""

import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from xml.etree import ElementTree

from scripts.external_stats.leetcode import (
    _fetch_leetcode_graphql,
    _parse_topic_counts,
)
from scripts.external_stats.profile_visuals import (
    MASTERY_FILENAME,
    PLATFORM_RENDERERS,
    VisualError,
    VisualValidationError,
    _normalize_topics,
    generate_all_visuals,
    ring_segments,
    tier_summary,
    top_topics,
    validate_visual_directory,
    validate_visual_svg,
    write_visuals,
)

SVG_NS = "{http://www.w3.org/2000/svg}"
PLATFORM_NAMES = {
    "leetcode": "LeetCode",
    "codeforces": "Codeforces",
    "codechef": "CodeChef",
    "hackerrank": "HackerRank",
    "hackerearth": "HackerEarth",
    "geeksforgeeks": "GeeksforGeeks",
}

TOPICS = {
    "advanced": [
        {"tagName": "Dynamic Programming", "tagSlug": "dynamic-programming", "problemsSolved": 42},
        {"tagName": "Graph Theory", "tagSlug": "graph-theory", "problemsSolved": 17},
        {"tagName": "Segment Tree", "tagSlug": "segment-tree", "problemsSolved": 9},
    ],
    "intermediate": [
        {"tagName": "Hash Table", "tagSlug": "hash-table", "problemsSolved": 55},
        {"tagName": "Binary Search", "tagSlug": "binary-search", "problemsSolved": 31},
        {"tagName": "Two Pointers", "tagSlug": "two-pointers", "problemsSolved": 12},
    ],
    "fundamental": [
        {"tagName": "Array", "tagSlug": "array", "problemsSolved": 120},
        {"tagName": "String", "tagSlug": "string", "problemsSolved": 64},
        {"tagName": "Sorting", "tagSlug": "sorting", "problemsSolved": 28},
    ],
}

TIMESTAMPS = {
    "LeetCode": "2026-12-13T11:04:20+00:00",
    "Codeforces": "2026-12-13T11:04:22+00:00",
    "CodeChef": "2026-12-13T11:04:23+00:00",
    "HackerRank": "2026-12-13T11:04:23+00:00",
    "HackerEarth": "2026-12-13T11:04:25+00:00",
    "GeeksforGeeks": "2026-12-13T11:04:26+00:00",
}


def platform(name, metrics, status="success", source_type="live", retrieved_at=None):
    return {
        "platform": name,
        "username": "prathamkashyap",
        "profile_url": "https://example.test/%s" % name.lower(),
        "metrics": metrics,
        "source": "test",
        "source_type": source_type,
        "retrieval_method": "test",
        "retrieved_at": retrieved_at or TIMESTAMPS[name],
        "status": status,
        "error": None,
    }


def full_data():
    return [
        platform(
            "LeetCode",
            {
                "solved": 598,
                "easy": 187,
                "medium": 322,
                "hard": 89,
                "global_rank": 150946,
                "acceptance_rate": 90.7,
                "streak_days": 168,
                "total_active_days": 172,
                "languages": {"C++": 577, "Java": 123},
                "badges_count": 13,
                "active_badge": "100 Days Badge 2026",
                "topic_problem_counts": TOPICS,
            },
        ),
        platform(
            "Codeforces",
            {"rating": 815, "max_rating": 815, "rank": "newbie", "max_rank": "newbie", "solved": 477},
        ),
        platform(
            "CodeChef",
            {
                "rating": 922,
                "max_rating": 922,
                "global_rank": 17165,
                "dsa_rating": 1067,
                "dsa_global_rank": 2341,
                "solved": 724,
                "stars": 1,
                "league": "Rookie League",
                "badges": ["Daily Streak - Diamond Badge", "Problem Solver - Gold Badge"],
            },
        ),
        platform(
            "HackerRank",
            {
                "total_challenges_solved": 472,
                "total_stars": 26,
                "skill_badges": {
                    "Problem Solving": {"stars": 6, "solved": 347, "points": 19394.0, "rank": 828},
                    "C++": {"stars": 5, "solved": 18, "points": 425.0, "rank": 66312},
                    "Java": {"stars": 5, "solved": 22, "points": 258.0, "rank": 234527},
                    "Python": {"stars": 5, "solved": 26, "points": 405.0, "rank": 357081},
                    "Sql": {"stars": 5, "solved": 58, "points": 1130.0, "rank": 1},
                },
                "verified_skills": ["Algorithm", "Data Structure", "SQL"],
            },
        ),
        platform(
            "HackerEarth",
            {
                "points": 7880,
                "solved": 319,
                "submissions": 390,
                "badges_count": 21,
                "badges": ["Data Structures - 1 Star", "Algorithms - 2 Stars", "Master"],
            },
        ),
        platform(
            "GeeksforGeeks",
            {
                "coding_score": 958,
                "solved": 242,
                "basic_solved": 12,
                "easy_solved": 55,
                "medium_solved": 142,
                "hard_solved": 33,
                "active_days_2026": 95,
                "current_streak_days": 95,
                "longest_streak_days": 95,
                "potd_solved": 95,
                "monthly_score": 78,
                "submissions_2026": 240,
            },
        ),
    ]


def text_content(svg):
    root = ElementTree.fromstring(svg)
    return " ".join(
        "".join(element.itertext()) for element in root.iter(SVG_NS + "text")
    )


class TestPlatformFigures(unittest.TestCase):
    def test_seven_assets_are_generated(self):
        visuals = generate_all_visuals(full_data())
        self.assertEqual(len(visuals), 7)
        for name in PLATFORM_RENDERERS:
            self.assertIn("platforms/%s.svg" % name, visuals)
        self.assertIn(MASTERY_FILENAME, visuals)

    def test_each_platform_figure_is_independent(self):
        visuals = generate_all_visuals(full_data())
        for key in [name for name in visuals if name.startswith("platforms/")]:
            slug = key.split("/")[1].replace(".svg", "")
            own = PLATFORM_NAMES[slug]
            svg = visuals[key]
            self.assertIn(own, svg)
            for other in PLATFORM_NAMES.values():
                if other != own:
                    self.assertNotIn(other, svg, "%s leaked into %s" % (other, key))

    def test_metric_mapping(self):
        visuals = generate_all_visuals(full_data())
        expected = {
            "leetcode": ["598", "187", "322", "89", "#150,946", "90.7%", "168 DAY STREAK", "172 ACTIVE DAYS", "C++ 577", "100 Days Badge 2026", "13 badges"],
            "codeforces": ["815", "477", "NEWBIE", "MAXIMUM RATING"],
            "codechef": ["922", "1,067", "#2,341", "#17,165", "724", "ROOKIE LEAGUE", "Daily Streak - Diamond Badge"],
            "hackerrank": ["472", "26", "347 solved", "#828", "#1", "Problem Solving", "SQL"],
            "hackerearth": ["7,880", "319", "390", "21", "Data Structures - 1 Star"],
            "geeksforgeeks": ["958", "242", "55", "142", "33", "12", "95", "78", "240"],
        }
        for slug, values in expected.items():
            with self.subTest(platform=slug):
                svg = visuals["platforms/%s.svg" % slug]
                for value in values:
                    self.assertIn(value, svg)

    def test_missing_optional_metrics(self):
        minimal = [
            platform("LeetCode", {"solved": 5}),
            platform("Codeforces", {"rating": 5}),
            platform("CodeChef", {"rating": 5}),
            platform("HackerRank", {"total_challenges_solved": 5}),
            platform("HackerEarth", {"points": 5}),
            platform("GeeksforGeeks", {"coding_score": 5}),
        ]
        visuals = generate_all_visuals(minimal)
        for svg in visuals.values():
            self.assertTrue(validate_visual_svg(svg))
        self.assertGreaterEqual(visuals["platforms/leetcode.svg"].count("n/a"), 3)

    def test_partial_retrieval(self):
        data = [platform("Codeforces", {"rating": 10}, status="partial")]
        visuals = generate_all_visuals(data)
        self.assertIn("PARTIAL", visuals["platforms/codeforces.svg"])

    def test_snapshot_fallback_keeps_capture_date(self):
        data = [
            platform(
                "LeetCode",
                {"solved": 10},
                source_type="screenshot_snapshot",
                retrieved_at="2026-10-07",
            )
        ]
        svg = generate_all_visuals(data)["platforms/leetcode.svg"]
        self.assertIn("SNAPSHOT", svg)
        self.assertIn("verified 2026-10-07", svg)

    def test_invalid_numeric_values_are_not_displayed(self):
        data = [
            platform(
                "LeetCode",
                {
                    "solved": "abc",
                    "easy": True,
                    "global_rank": -5,
                    "acceptance_rate": 500,
                    "streak_days": float("nan"),
                },
            )
        ]
        texts = text_content(generate_all_visuals(data)["platforms/leetcode.svg"])
        for invalid in ("abc", "True", "500", "-5", "nan"):
            self.assertNotIn(invalid, texts)

    def test_xml_escaping(self):
        data = [platform("LeetCode", {"solved": 1, "active_badge": '<script>&"</script>'})]
        svg = generate_all_visuals(data)["platforms/leetcode.svg"]
        self.assertIn("&lt;script&gt;", svg)
        self.assertNotIn("<script>", svg)
        self.assertTrue(validate_visual_svg(svg))

    def test_timestamp_and_source_type(self):
        visuals = generate_all_visuals(full_data())
        self.assertIn("2026-12-13 11:04 UTC", visuals["platforms/leetcode.svg"])
        self.assertEqual(visuals["platforms/leetcode.svg"].count("LIVE"), 1)
        self.assertIn("SNAPSHOT", generate_all_visuals(
            [platform("CodeChef", {"rating": 1}, source_type="screenshot_snapshot", retrieved_at="2026-10-07")]
        )["platforms/codechef.svg"])

    def test_missing_platform_records(self):
        visuals = generate_all_visuals([])
        for slug, name in PLATFORM_NAMES.items():
            self.assertIn(
                "No %s statistics available for this run." % name,
                visuals["platforms/%s.svg" % slug],
            )

    def test_deterministic_output(self):
        self.assertEqual(generate_all_visuals(full_data()), generate_all_visuals(full_data()))

    def test_namespace_and_viewbox(self):
        visuals = generate_all_visuals(full_data())
        master = ElementTree.fromstring(visuals[MASTERY_FILENAME])
        self.assertEqual(master.tag, SVG_NS + "svg")
        self.assertEqual(master.get("viewBox"), "0 0 900 960")
        for name, svg in visuals.items():
            root = ElementTree.fromstring(svg)
            self.assertEqual(root.tag, SVG_NS + "svg", name)
            self.assertEqual(root.get("viewBox"), "0 0 720 440" if name.startswith("platforms/") else "0 0 900 960")

    def test_no_external_resources(self):
        for svg in generate_all_visuals(full_data()).values():
            root = ElementTree.fromstring(svg)
            for element in root.iter():
                tag = element.tag.rsplit("}", 1)[-1]
                self.assertNotIn(tag, ("script", "foreignObject", "image"))
                for attribute, value in element.attrib.items():
                    local = attribute.rsplit("}", 1)[-1]
                    if local.startswith("on"):
                        self.fail("event handler attribute present")
                    if local == "href" and tag != "a":
                        self.assertFalse(value.startswith(("http", "//")))

    def test_no_combined_platform_totals(self):
        visuals = generate_all_visuals(full_data())
        for name in ("platforms/leetcode.svg", "platforms/codeforces.svg"):
            texts = text_content(visuals[name])
            self.assertNotIn("1,075", texts)
            self.assertNotIn("1075", texts)


class TestMasteryChart(unittest.TestCase):
    def test_tier_membership_is_preserved(self):
        topics = _normalize_topics({"topic_problem_counts": TOPICS})
        self.assertEqual([t["name"] for t in topics["advanced"]], ["Dynamic Programming", "Graph Theory", "Segment Tree"])
        self.assertIn("Hash Table", [t["name"] for t in topics["intermediate"]])
        self.assertIn("Array", [t["name"] for t in topics["fundamental"]])

    def test_duplicate_topics_keep_maximum(self):
        topics = _normalize_topics(
            {"topic_problem_counts": {"advanced": [
                {"tagName": "DP", "tagSlug": "dp", "problemsSolved": 5},
                {"tagName": "DP", "tagSlug": "dp", "problemsSolved": 9},
            ]}}
        )
        self.assertEqual(len(topics["advanced"]), 1)
        self.assertEqual(topics["advanced"][0]["count"], 9)

    def test_malformed_entries_are_dropped(self):
        topics = _normalize_topics(
            {"topic_problem_counts": {"fundamental": [
                None, "junk",
                {"tagName": "", "problemsSolved": 1},
                {"tagName": "Negative", "problemsSolved": -1},
                {"tagName": "Boolean", "problemsSolved": True},
                {"tagName": "Valid", "problemsSolved": 3},
            ]}}
        )
        self.assertEqual([t["name"] for t in topics["fundamental"]], ["Valid"])

    def test_zero_count_topics_do_not_create_phantom_segments(self):
        segments = ring_segments([{"name": "Zero", "count": 0}, {"name": "Real", "count": 10}])
        self.assertEqual(len(segments), 1)
        self.assertEqual(segments[0]["name"], "Real")

    def test_angular_proportions(self):
        segments = ring_segments([{"name": "A", "count": 1}, {"name": "B", "count": 3}])
        span_a = segments[0]["end"] - segments[0]["start"]
        span_b = segments[1]["end"] - segments[1]["start"]
        self.assertAlmostEqual(span_b / span_a, 3.0, places=6)

    def test_top_topics_ordering_and_deduplication(self):
        ranked = top_topics(_normalize_topics({"topic_problem_counts": TOPICS}))
        self.assertEqual([item["name"] for item in ranked], ["Array", "String", "Hash Table"])
        self.assertEqual([item["count"] for item in ranked], [120, 64, 55])

    def test_tier_aggregates(self):
        summary = tier_summary(_normalize_topics({"topic_problem_counts": TOPICS}))
        self.assertEqual(summary["advanced"]["total"], 68)
        self.assertEqual(summary["intermediate"]["total"], 98)
        self.assertEqual(summary["fundamental"]["total"], 212)
        self.assertEqual(summary["advanced"]["top"]["name"], "Dynamic Programming")

    def test_overlap_is_labelled_as_associations(self):
        svg = generate_all_visuals(full_data())[MASTERY_FILENAME]
        self.assertIn("TOPIC-TAGGED SOLVES", svg)
        self.assertIn("not unique problems", svg)
        self.assertNotIn("UNIQUE PROBLEMS SOLVED", svg)

    def test_empty_topics_render_unavailable_without_segments(self):
        svg = generate_all_visuals([])[MASTERY_FILENAME]
        self.assertIn("Topic data unavailable", svg)
        root = ElementTree.fromstring(svg)
        titled = [el for el in root.iter(SVG_NS + "path") if el.find(SVG_NS + "title") is not None]
        self.assertEqual(titled, [])

    def test_every_segment_has_accessible_title(self):
        svg = generate_all_visuals(full_data())[MASTERY_FILENAME]
        root = ElementTree.fromstring(svg)
        titles = [
            el.find(SVG_NS + "title").text
            for el in root.iter(SVG_NS + "path")
            if el.find(SVG_NS + "title") is not None
        ]
        self.assertEqual(len(titles), 9)
        for title in titles:
            self.assertEqual(title.count(" · "), 2)
            self.assertIn(title.split(" · ")[0], ("Advanced", "Intermediate", "Fundamental"))

    def test_mastery_is_deterministic(self):
        first = generate_all_visuals(full_data())[MASTERY_FILENAME]
        second = generate_all_visuals(full_data())[MASTERY_FILENAME]
        self.assertEqual(first, second)


class TestLeetCodeTopicProvider(unittest.TestCase):
    def test_query_structure(self):
        queries = []

        def fake_execute(query, variables, timeout=15):
            queries.append(query)
            return None

        with patch("scripts.external_stats.leetcode._execute_graphql", side_effect=fake_execute):
            _fetch_leetcode_graphql("prathamkashyap", "https://leetcode.com/u/prathamkashyap/")

        topic_queries = [query for query in queries if "tagProblemCounts" in query]
        self.assertEqual(len(topic_queries), 1)
        query = topic_queries[0]
        for token in ("advanced", "intermediate", "fundamental", "tagName", "tagSlug", "problemsSolved"):
            self.assertIn(token, query)

    def test_parse_valid_tiers(self):
        parsed = _parse_topic_counts(TOPICS)
        self.assertEqual(set(parsed), {"advanced", "intermediate", "fundamental"})
        self.assertEqual(parsed["advanced"][0]["tagName"], "Dynamic Programming")
        self.assertEqual(parsed["advanced"][0]["problemsSolved"], 42)

    def test_parse_empty(self):
        self.assertIsNone(_parse_topic_counts({}))
        self.assertIsNone(_parse_topic_counts({"advanced": [], "intermediate": [], "fundamental": []}))
        self.assertIsNone(_parse_topic_counts(None))

    def test_parse_missing_fields(self):
        parsed = _parse_topic_counts(
            {"advanced": [
                {"tagName": "No Count"},
                {"problemsSolved": 4},
                {"tagName": "No Slug", "problemsSolved": 2},
            ]}
        )
        self.assertEqual([t["tagName"] for t in parsed["advanced"]], ["No Slug"])
        self.assertEqual(parsed["advanced"][0]["tagSlug"], "no-slug")

    def test_parse_malformed_entries(self):
        parsed = _parse_topic_counts(
            {"intermediate": [
                None,
                {"tagName": "", "problemsSolved": 1},
                {"tagName": "Bool", "problemsSolved": True},
                {"tagName": "Neg", "problemsSolved": -2},
                {"tagName": "Str", "problemsSolved": "3"},
                {"tagName": "Ok", "tagSlug": "ok", "problemsSolved": 3},
            ]}
        )
        self.assertEqual([t["tagName"] for t in parsed["intermediate"]], ["Ok"])

    def test_parse_duplicates_keep_max(self):
        parsed = _parse_topic_counts(
            {"fundamental": [
                {"tagName": "Array", "tagSlug": "array", "problemsSolved": 5},
                {"tagName": "Array", "tagSlug": "array", "problemsSolved": 9},
            ]}
        )
        self.assertEqual(len(parsed["fundamental"]), 1)
        self.assertEqual(parsed["fundamental"][0]["problemsSolved"], 9)

    def test_zero_count_topic_is_preserved_in_data(self):
        parsed = _parse_topic_counts(
            {"fundamental": [{"tagName": "Zero", "tagSlug": "zero", "problemsSolved": 0}]}
        )
        self.assertEqual(parsed["fundamental"][0]["problemsSolved"], 0)

    def test_topic_failure_does_not_invalidate_core_statistics(self):
        profile_fixture = {
            "data": {
                "matchedUser": {
                    "username": "u",
                    "profile": {"ranking": 10},
                    "submitStats": {
                        "acSubmissionNum": [
                            {"difficulty": "All", "count": 10, "submissions": 12},
                            {"difficulty": "Easy", "count": 4, "submissions": 5},
                            {"difficulty": "Medium", "count": 4, "submissions": 5},
                            {"difficulty": "Hard", "count": 2, "submissions": 2},
                        ],
                        "totalSubmissionNum": [{"difficulty": "All", "submissions": 15}],
                    },
                }
            }
        }

        def fake_execute(query, variables, timeout=15):
            if "userPublicProfile" in query:
                return profile_fixture
            return None

        with patch("scripts.external_stats.leetcode._execute_graphql", side_effect=fake_execute):
            stats = _fetch_leetcode_graphql("u", "https://leetcode.com/u/u/")

        self.assertNotEqual(stats.status.value, "failed")
        self.assertEqual(stats.metrics["solved"], 10)
        self.assertNotIn("topic_problem_counts", stats.metrics)

    def test_topic_data_is_attached_when_available(self):
        topic_fixture = {"data": {"matchedUser": {"tagProblemCounts": TOPICS}}}

        def fake_execute(query, variables, timeout=15):
            if "tagProblemCounts" in query:
                return topic_fixture
            return None

        with patch("scripts.external_stats.leetcode._execute_graphql", side_effect=fake_execute):
            stats = _fetch_leetcode_graphql("u", "https://leetcode.com/u/u/")

        self.assertIn("topic_problem_counts", stats.metrics)
        self.assertEqual(
            stats.metrics["topic_problem_counts"]["fundamental"][0]["tagName"],
            "Array",
        )


class TestWritingAndValidation(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def test_write_and_validate_directory(self):
        source = self.root / "external-stats.json"
        source.write_text(json.dumps(full_data()), encoding="utf-8")
        output = self.root / "generated"

        written = write_visuals(source, output)

        self.assertEqual(len(written), 7)
        self.assertEqual(len(validate_visual_directory(output)), 7)

    def test_invalid_json_writes_nothing(self):
        source = self.root / "external-stats.json"
        source.write_text("{not json", encoding="utf-8")
        output = self.root / "generated"
        with self.assertRaises(VisualError):
            write_visuals(source, output)
        self.assertFalse(output.exists())

    def test_missing_assets_fail_validation(self):
        with self.assertRaises(VisualValidationError):
            validate_visual_directory(self.root / "empty")

    def test_malformed_markup_is_rejected(self):
        with self.assertRaises(VisualValidationError):
            validate_visual_svg("<svg><text>unclosed</svg>")

    def test_external_image_is_rejected(self):
        svg = (
            '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10">'
            '<image href="https://example.test/x.png"/></svg>'
        )
        with self.assertRaises(VisualValidationError):
            validate_visual_svg(svg)


if __name__ == "__main__":
    unittest.main()
