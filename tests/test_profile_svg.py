"""
Synthetic tests for the LeetCode/HackerRank SVG profile dashboard.

No network access, screenshots or real platform data are used.
"""

import json
import tempfile
import unittest
from pathlib import Path
from xml.etree import ElementTree

from scripts.external_stats.profile_svg import (
    ProfileSvgError,
    SvgValidationError,
    generate_profile_svg,
    validate_profile_svg,
    write_profile_svg,
)

RETRIEVED = "2026-12-13T11:04:20.199673+00:00"
SVG_NS = "{http://www.w3.org/2000/svg}"


def platform(
    name,
    metrics,
    status="success",
    source_type="live",
    retrieved_at=RETRIEVED,
):
    return {
        "platform": name,
        "username": "prathamkashyap",
        "profile_url": "https://example.test/%s" % name.lower(),
        "metrics": metrics,
        "source": "test",
        "source_type": source_type,
        "retrieval_method": "test",
        "retrieved_at": retrieved_at,
        "status": status,
        "error": None,
    }


def leetcode_metrics():
    return {
        "solved": 598,
        "easy": 187,
        "medium": 322,
        "hard": 89,
        "global_rank": 150946,
        "acceptance_rate": 90.7,
        "streak_days": 168,
        "total_active_days": 172,
        "languages": {"C++": 577, "Java": 123, "Python3": 123, "Pandas": 15},
        "active_badge": "100 Days Badge 2026",
    }


def hackerrank_metrics():
    return {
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
        "member_since": "2021-01-18",
        "country": "India",
        "level": 5,
    }


def full_data():
    return [
        platform("LeetCode", leetcode_metrics()),
        platform("HackerRank", hackerrank_metrics()),
    ]


def text_content(svg):
    root = ElementTree.fromstring(svg)
    return " ".join("".join(element.itertext()) for element in root.iter(SVG_NS + "text"))


class TestProfileSvgGeneration(unittest.TestCase):
    def test_valid_leetcode_and_hackerrank_data(self):
        svg = generate_profile_svg(full_data())
        self.assertTrue(validate_profile_svg(svg))
        self.assertIn("598", svg)
        self.assertIn("187", svg)
        self.assertIn("322", svg)
        self.assertIn("89", svg)
        self.assertIn("#150,946", svg)
        self.assertIn("90.7%", svg)
        self.assertIn("168 days", svg)
        self.assertIn("100 Days Badge 2026", svg)
        self.assertIn("472", svg)
        self.assertIn("347 solved", svg)
        self.assertIn("19,394 pts", svg)
        self.assertIn("rank #828", svg)
        self.assertIn("1,130 pts", svg)
        self.assertIn("rank #1", svg)

    def test_namespace_and_viewbox(self):
        root = ElementTree.fromstring(generate_profile_svg(full_data()))
        self.assertEqual(root.tag, SVG_NS + "svg")
        self.assertEqual(root.get("viewBox"), "0 0 1200 680")

    def test_missing_optional_metrics(self):
        svg = generate_profile_svg(
            [
                platform("LeetCode", {"solved": 10}),
                platform("HackerRank", {"total_challenges_solved": 5}),
            ]
        )
        self.assertTrue(validate_profile_svg(svg))
        self.assertIn("10", svg)
        self.assertGreaterEqual(svg.count("n/a"), 4)
        self.assertIn("unrated", svg)
        self.assertIn("solved n/a", svg)

    def test_unavailable_platform_data(self):
        svg = generate_profile_svg(
            [
                platform("LeetCode", {}, status="failed"),
                platform("HackerRank", {}, status="unavailable"),
            ]
        )
        self.assertTrue(validate_profile_svg(svg))
        self.assertIn("No LeetCode statistics available for this run.", svg)
        self.assertIn("No HackerRank statistics available for this run.", svg)
        self.assertIn("FAILED", svg)
        self.assertNotIn("0 solved", svg)

    def test_partial_retrieval(self):
        svg = generate_profile_svg(
            [
                platform("LeetCode", {"solved": 42}, status="partial"),
                platform("HackerRank", hackerrank_metrics(), status="partial"),
            ]
        )
        self.assertIn("PARTIAL", svg)
        self.assertIn("42", svg)
        self.assertTrue(validate_profile_svg(svg))

    def test_snapshot_fallback_is_labelled_with_capture_date(self):
        svg = generate_profile_svg(
            [
                platform(
                    "LeetCode",
                    leetcode_metrics(),
                    source_type="screenshot_snapshot",
                    retrieved_at="2026-10-07",
                ),
                platform("HackerRank", hackerrank_metrics()),
            ]
        )
        self.assertIn("SNAPSHOT", svg)
        self.assertIn("Snapshot verified 2026-10-07", svg)
        self.assertIn("LIVE", svg)
        self.assertIn("Last retrieved", svg)

    def test_retrieval_timestamps_and_source_types(self):
        svg = generate_profile_svg(full_data())
        self.assertIn("Last retrieved 2026-12-13 11:04 UTC", svg)
        self.assertEqual(svg.count("LIVE"), 2)
        self.assertNotIn("SNAPSHOT", svg)

    def test_xml_escaping(self):
        metrics = leetcode_metrics()
        metrics["active_badge"] = '<script>alert("x") & co</script>'
        data = [platform("LeetCode", metrics), platform("HackerRank", hackerrank_metrics())]
        data[0]["username"] = 'user&"name'

        svg = generate_profile_svg(data)

        self.assertTrue(validate_profile_svg(svg))
        self.assertIn("&lt;script&gt;", svg)
        self.assertIn("&amp; co", svg)
        self.assertNotIn("<script>alert", svg)
        self.assertNotIn('user&"name', svg)
        self.assertIn("user&amp;", svg)

    def test_invalid_numeric_values_render_unavailable(self):
        svg = generate_profile_svg(
            [
                platform(
                    "LeetCode",
                    {
                        "solved": "abc",
                        "easy": True,
                        "global_rank": -5,
                        "acceptance_rate": 150,
                        "streak_days": float("nan"),
                    },
                ),
                platform("HackerRank", {"total_challenges_solved": "many"}),
            ]
        )
        self.assertTrue(validate_profile_svg(svg))
        self.assertNotIn("True", text_content(svg))
        self.assertNotIn("150", text_content(svg))
        self.assertNotIn("-5", text_content(svg))
        self.assertNotIn("nan", text_content(svg).lower())
        self.assertIn("n/a", svg)

    def test_missing_platform_entries(self):
        svg = generate_profile_svg([])
        self.assertTrue(validate_profile_svg(svg))
        self.assertIn("No LeetCode statistics available for this run.", svg)
        self.assertIn("No HackerRank statistics available for this run.", svg)
        self.assertIn("handle unavailable", svg)

    def test_snapshot_timestamp_is_not_replaced(self):
        svg = generate_profile_svg(
            [
                platform(
                    "LeetCode",
                    leetcode_metrics(),
                    source_type="screenshot_snapshot",
                    retrieved_at="2026-10-07",
                )
            ]
        )
        self.assertIn("2026-10-07", svg)
        self.assertNotIn("Last retrieved", svg)

    def test_deterministic_output(self):
        first = generate_profile_svg(full_data())
        second = generate_profile_svg(full_data())
        self.assertEqual(first, second)

    def test_no_combined_platform_total(self):
        texts = text_content(generate_profile_svg(full_data()))
        self.assertNotIn("1,070", texts)
        self.assertNotIn("1070", texts)

    def test_no_fabricated_denominators(self):
        texts = text_content(generate_profile_svg(full_data()))
        self.assertNotIn("/6", texts)
        self.assertNotIn("out of", texts.lower())
        self.assertEqual(texts.count("%"), 1)

    def test_no_external_resource_dependencies(self):
        root = ElementTree.fromstring(generate_profile_svg(full_data()))
        for element in root.iter():
            tag = element.tag.rsplit("}", 1)[-1]
            self.assertNotIn(tag, ("script", "foreignObject", "image"))
            for attribute, value in element.attrib.items():
                local = attribute.rsplit("}", 1)[-1]
                if local == "href" and (value.startswith("http") or value.startswith("//")):
                    self.assertEqual(tag, "a")


class TestProfileSvgValidation(unittest.TestCase):
    def test_well_formed_generated_svg_passes(self):
        self.assertTrue(validate_profile_svg(generate_profile_svg(full_data())))

    def test_external_image_is_rejected(self):
        svg = (
            '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10">'
            '<image href="https://example.test/x.png"/></svg>'
        )
        with self.assertRaises(SvgValidationError):
            validate_profile_svg(svg)

    def test_script_is_rejected(self):
        svg = (
            '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10">'
            "<script>alert(1)</script></svg>"
        )
        with self.assertRaises(SvgValidationError):
            validate_profile_svg(svg)

    def test_event_handler_is_rejected(self):
        svg = (
            '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10">'
            '<rect onclick="x()" width="1" height="1"/></svg>'
        )
        with self.assertRaises(SvgValidationError):
            validate_profile_svg(svg)

    def test_malformed_xml_is_rejected(self):
        with self.assertRaises(SvgValidationError):
            validate_profile_svg("<svg><text>unclosed</svg>")

    def test_missing_viewbox_is_rejected(self):
        svg = '<svg xmlns="http://www.w3.org/2000/svg"><text>hi</text></svg>'
        with self.assertRaises(SvgValidationError):
            validate_profile_svg(svg)


class TestProfileSvgWriter(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def test_writes_valid_svg(self):
        source = self.root / "external-stats.json"
        source.write_text(json.dumps(full_data()), encoding="utf-8")
        output = self.root / "coding-profile.svg"

        written = write_profile_svg(source, output)

        self.assertEqual(written, output)
        self.assertTrue(output.exists())
        self.assertTrue(validate_profile_svg(output.read_text(encoding="utf-8")))

    def test_invalid_json_is_rejected_and_output_preserved(self):
        source = self.root / "external-stats.json"
        source.write_text("{not json", encoding="utf-8")
        output = self.root / "coding-profile.svg"
        output.write_text("OLD", encoding="utf-8")

        with self.assertRaises(ProfileSvgError):
            write_profile_svg(source, output)
        self.assertEqual(output.read_text(encoding="utf-8"), "OLD")

    def test_non_list_payload_is_rejected(self):
        source = self.root / "external-stats.json"
        source.write_text(json.dumps({"platform": "LeetCode"}), encoding="utf-8")
        with self.assertRaises(ProfileSvgError):
            write_profile_svg(source, self.root / "coding-profile.svg")


if __name__ == "__main__":
    unittest.main()
