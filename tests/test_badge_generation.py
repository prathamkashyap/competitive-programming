"""
Synthetic tests for platform-native badge generation.

No network access and no real platform data are used.
"""

import tempfile
import unittest
from pathlib import Path
from xml.etree import ElementTree

from scripts.external_stats.badge_generator import (
    BADGE_ACCENTS,
    generate_all_badges,
    generate_svg_badge,
    validate_badge_svg,
)
from scripts.external_stats.platform_logos import LOGO_PATHS

SVG_NS = "{http://www.w3.org/2000/svg}"


def external_stats():
    return [
        {"platform": "LeetCode", "metrics": {"solved": 598}},
        {"platform": "Codeforces", "metrics": {"rating": 815}},
        {"platform": "CodeChef", "metrics": {"rating": 922}},
        {"platform": "HackerRank", "metrics": {"total_challenges_solved": 472}},
        {"platform": "HackerEarth", "metrics": {"solved": 319}},
        {"platform": "GeeksforGeeks", "metrics": {"solved": 242}},
    ]


def repo_stats():
    return {
        "total_files": 515,
        "by_category": {"solution": 494, "template": 17},
        "by_platform": {"codeforces": 492, "hackerrank": 2},
        "by_language": {"C++": 511, "Java": 2, "Python": 2},
        "codeforces_by_rating": {
            "800-999": 154,
            "1000-1199": 84,
            "1200-1399": 119,
            "1400-1599": 63,
            "1600-1799": 27,
            "1800-1999": 18,
            "2000+": 1,
        },
        "documentation_counts": {
            "notes": 20,
            "pattern_guides": 10,
            "interview_guides": 4,
        },
    }


class TestBadgeGeneration(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def _generate(self, stats=None, repo=None):
        return generate_all_badges(
            stats if stats is not None else external_stats(),
            repo if repo is not None else repo_stats(),
            self.root,
        )

    def test_one_badge_per_platform_and_repository(self):
        paths = self._generate()
        self.assertEqual(
            set(paths),
            {
                "leetcode", "codeforces", "codechef",
                "hackerrank", "hackerearth", "geeksforgeeks", "repo",
            },
        )
        self.assertEqual(len(list(self.root.glob("*.svg"))), 7)

    def test_logo_identity_and_values(self):
        self._generate()
        expected = {
            "leetcode-solved.svg": ("leetcode", "598"),
            "codeforces-rating.svg": ("codeforces", "815"),
            "codechef-rating.svg": ("codechef", "922"),
            "hackerrank-solved.svg": ("hackerrank", "472"),
            "hackerearth-solved.svg": ("hackerearth", "319"),
            "geeksforgeeks-solved.svg": ("geeksforgeeks", "242"),
        }
        for filename, (slug, value) in expected.items():
            text = (self.root / filename).read_text(encoding="utf-8")
            self.assertIn(LOGO_PATHS[slug][:24], text, filename)
            self.assertIn(value, text, filename)
            self.assertIn(BADGE_ACCENTS[slug], text, filename)

    def test_repository_badge_is_separate(self):
        self._generate()
        text = (self.root / "repo-solutions.svg").read_text(encoding="utf-8")
        self.assertIn("494", text)
        self.assertIn("prathamkashyap /", text)
        self.assertIn("competitive-programming", text)
        self.assertIn("solutions in the library", text)
        self.assertIn("Codeforces solutions by problem rating", text)
        self.assertIn("Composition", text)
        self.assertIn("515 code files", text)
        self.assertIn("17", text)
        self.assertIn("20", text)
        for slug in ("leetcode", "codechef", "hackerearth", "geeksforgeeks"):
            self.assertNotIn(slug, text.lower())

    def test_repository_badge_is_a_wide_card(self):
        self._generate()
        root = ElementTree.fromstring(
            (self.root / "repo-solutions.svg").read_text(encoding="utf-8")
        )
        self.assertEqual(root.get("viewBox"), "0 0 1200 208")
        self.assertEqual(root.get("width"), "1200")
        self.assertEqual(root.get("height"), "208")
        width, height = 1200, 208
        self.assertGreater(width / height, 5)

    def test_every_generated_badge_passes_validator(self):
        from scripts.external_stats.badge_generator import validate_badge_svg

        self._generate()
        for path in self.root.glob("*.svg"):
            self.assertTrue(validate_badge_svg(path), path.name)

    def test_missing_metric_still_generates_badge(self):
        stats = [{"platform": "Codeforces", "metrics": {}}]
        self._generate(stats=stats)
        text = (self.root / "codeforces-rating.svg").read_text(encoding="utf-8")
        self.assertIn("n/a", text)

    def test_missing_platform_still_generates_badge(self):
        self._generate(stats=[])
        for filename in (
            "leetcode-solved.svg", "codeforces-rating.svg", "codechef-rating.svg",
            "hackerrank-solved.svg", "hackerearth-solved.svg", "geeksforgeeks-solved.svg",
        ):
            self.assertIn("n/a", (self.root / filename).read_text(encoding="utf-8"))

    def test_deterministic(self):
        first = {key: Path(value).read_text(encoding="utf-8") for key, value in self._generate().items()}
        second = {key: Path(value).read_text(encoding="utf-8") for key, value in self._generate().items()}
        self.assertEqual(first, second)

    def test_badges_are_self_contained(self):
        for path in self.root.glob("*.svg"):
            root = ElementTree.fromstring(path.read_text(encoding="utf-8"))
            self.assertEqual(root.tag, SVG_NS + "svg")
            self.assertTrue(root.get("viewBox"))
            for element in root.iter():
                tag = element.tag.rsplit("}", 1)[-1]
                self.assertNotIn(tag, ("script", "image", "foreignObject"))
                for attribute, value in element.attrib.items():
                    local = attribute.rsplit("}", 1)[-1]
                    if local == "href":
                        self.assertEqual(tag, "a")
                        self.assertFalse(value.startswith(("http", "//")))



class TestBadgeValidation(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self):
        self._tmp.cleanup()

    def _write(self, content):
        path = self.root / "badge.svg"
        path.write_text(content, encoding="utf-8")
        return path

    def test_generated_badge_passes(self):
        path = self.root / "generated.svg"
        generate_svg_badge("LeetCode", "598", filename=path)
        self.assertTrue(validate_badge_svg(path))

    def test_malformed_xml_is_rejected(self):
        path = self._write("<svg><text>unclosed</svg>")
        with self.assertRaises(ValueError):
            validate_badge_svg(path)

    def test_missing_viewbox_is_rejected(self):
        path = self._write('<svg xmlns="http://www.w3.org/2000/svg"></svg>')
        with self.assertRaises(ValueError):
            validate_badge_svg(path)

    def test_wrong_namespace_is_rejected(self):
        path = self._write('<svg xmlns="https://example.test/not-svg" viewBox="0 0 10 10"></svg>')
        with self.assertRaises(ValueError):
            validate_badge_svg(path)

    def test_forbidden_elements_are_rejected(self):
        for tag in ("script", "image", "foreignObject"):
            with self.subTest(tag=tag):
                path = self._write(
                    '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10"><%s/></svg>' % tag
                )
                with self.assertRaises(ValueError):
                    validate_badge_svg(path)

    def test_missing_file_is_rejected(self):
        with self.assertRaises(ValueError):
            validate_badge_svg(self.root / "missing.svg")


if __name__ == "__main__":
    unittest.main()
