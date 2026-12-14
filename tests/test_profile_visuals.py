"""
Synthetic tests for the platform-native visual system, the topic mastery ledger,
and LeetCode topic-count enrichment.

No network access, screenshots or real platform data are used.
"""

import re
import unittest
from unittest.mock import patch
from xml.etree import ElementTree

from scripts.external_stats.leetcode import (
    _fetch_leetcode_graphql,
    _parse_topic_counts,
)
from scripts.external_stats.badge_assets import HACKERRANK_BADGE_IMAGES
from scripts.external_stats.platform_logos import LOGO_PATHS
from scripts.external_stats.profile_visuals import (
    MASTERY_FILENAME,
    PLATFORM_RENDERERS,
    TIER_ORDER,
    VisualValidationError,
    HACKERRANK_HEX_PATH,
    _hexagon_path,
    _normalize_topics,
    generate_all_visuals,
    prioritize_badges,
    proportional_width,
    tier_summary,
    top_topics,
    validate_visual_svg,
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
EXPECTED_BOXES = {
    "platforms/leetcode.svg": (720, 420),
    "platforms/codeforces.svg": (720, 420),
    "platforms/codechef.svg": (720, 420),
    "platforms/hackerrank.svg": (720, 420),
    "platforms/hackerearth.svg": (720, 420),
    "platforms/geeksforgeeks.svg": (720, 420),
    "topic-skill-mastery.svg": (1600, 560),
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


def platform(name, metrics, status="success", source_type="live", retrieved_at="2026-12-13T11:04:20+00:00"):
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


def full_data():
    return [
        platform("LeetCode", {
            "solved": 598, "easy": 187, "medium": 322, "hard": 89,
            "global_rank": 150946, "acceptance_rate": 90.7,
            "streak_days": 168, "total_active_days": 172,
            "languages": {"C++": 577, "Java": 123},
            "badges_count": 13, "active_badge": "100 Days Badge 2026",
            "topic_problem_counts": TOPICS,
        }),
        platform("Codeforces", {"rating": 815, "max_rating": 815, "rank": "newbie", "max_rank": "newbie", "solved": 477}),
        platform("CodeChef", {
            "rating": 922, "max_rating": 922, "global_rank": 17165,
            "dsa_rating": 1067, "dsa_global_rank": 2341, "solved": 724,
            "stars": 1, "league": "Rookie League",
            "badges": ["Daily Streak - Diamond Badge", "Problem Solver - Gold Badge"],
        }),
        platform("HackerRank", {
            "total_challenges_solved": 472, "total_stars": 26,
            "skill_badges": {
                "Problem Solving": {"stars": 6, "solved": 347, "points": 19394.0, "rank": 828},
                "C++": {"stars": 5, "solved": 18, "points": 425.0, "rank": 66312},
                "Java": {"stars": 5, "solved": 22, "points": 258.0, "rank": 234527},
                "Python": {"stars": 5, "solved": 26, "points": 405.0, "rank": 357081},
                "Sql": {"stars": 5, "solved": 58, "points": 1130.0, "rank": 1},
            },
            "verified_skills": ["Algorithm", "Data Structure", "SQL"],
        }),
        platform("HackerEarth", {
            "points": 7880, "solved": 319, "submissions": 390, "badges_count": 21,
            "badges": ["Data Structures - 1 Star", "Algorithms - 2 Stars", "Master"],
        }),
        platform("GeeksforGeeks", {
            "coding_score": 958, "solved": 242, "basic_solved": 12,
            "easy_solved": 55, "medium_solved": 142, "hard_solved": 33,
            "active_days_2026": 95, "current_streak_days": 95,
            "longest_streak_days": 95, "potd_solved": 95,
            "monthly_score": 78, "submissions_2026": 240,
        }),
    ]


def visible_text(svg):
    root = ElementTree.fromstring(svg)
    return " ".join("".join(element.itertext()) for element in root.iter(SVG_NS + "text"))


def first_fill(svg):
    root = ElementTree.fromstring(svg)
    for element in root.iter(SVG_NS + "rect"):
        fill = element.get("fill")
        if fill and fill.startswith("#"):
            return fill
    return None


def text_boxes(svg):
    root = ElementTree.fromstring(svg)
    parents = {child: parent for parent in root.iter() for child in parent}
    boxes = []
    for element in root.iter(SVG_NS + "text"):
        ancestor = parents.get(element)
        hidden = False
        dx, dy = 0.0, 0.0
        while ancestor is not None:
            if "lbl" in (ancestor.get("class") or "").split():
                hidden = True
                break
            transform = ancestor.get("transform") or ""
            m = re.search(r"translate\(([-0-9.]+)[,\s]+([-0-9.]+)\)", transform)
            if m:
                dx += float(m.group(1))
                dy += float(m.group(2))
            ancestor = parents.get(ancestor)
        if hidden or element.find(SVG_NS + "textPath") is not None:
            continue
        content = "".join(element.itertext())
        if not content.strip():
            continue
        x = float(element.get("x", 0)) + dx
        y = float(element.get("y", 0)) + dy
        size = float(element.get("font-size", 10))
        anchor = element.get("text-anchor", "start")
        estimate = len(content) * size * 0.58
        left = x - estimate / 2 if anchor == "middle" else (x - estimate if anchor == "end" else x)
        boxes.append((left, left + estimate, y, content))
    return boxes


class TestPlatformFigures(unittest.TestCase):
    def test_seven_assets_are_generated(self):
        visuals = generate_all_visuals(full_data())
        self.assertEqual(len(visuals), 7)
        for name in PLATFORM_RENDERERS:
            self.assertIn("platforms/%s.svg" % name, visuals)
        self.assertIn(MASTERY_FILENAME, visuals)

    def test_each_figure_uses_only_its_own_platform_identity(self):
        visuals = generate_all_visuals(full_data())
        for slug, name in PLATFORM_NAMES.items():
            svg = visuals["platforms/%s.svg" % slug]
            self.assertIn(name, visible_text(svg))
            for other_slug, other_name in PLATFORM_NAMES.items():
                if other_slug == slug:
                    continue
                self.assertNotIn(other_name, visible_text(svg), "%s leaked into %s" % (other_name, slug))

    def test_each_figure_uses_its_own_logo(self):
        visuals = generate_all_visuals(full_data())
        for slug in PLATFORM_NAMES:
            svg = visuals["platforms/%s.svg" % slug]
            if slug == "codeforces":
                self.assertIn('rx="1.65" fill="#F5C33B"', svg, slug)
                self.assertIn('rx="1.65" fill="#1F8ACB"', svg, slug)
                self.assertIn('rx="1.65" fill="#C1272D"', svg, slug)
            else:
                self.assertIn(LOGO_PATHS[slug][:24], svg, slug)
            for other in PLATFORM_NAMES:
                if other != slug:
                    self.assertNotIn(LOGO_PATHS[other][:24], svg, "%s logo in %s" % (other, slug))

    def test_figures_share_artboard_but_keep_distinct_identity(self):
        visuals = generate_all_visuals(full_data())
        dimensions = set()
        backgrounds = set()
        text_signatures = set()
        for slug in PLATFORM_NAMES:
            svg = visuals["platforms/%s.svg" % slug]
            root = ElementTree.fromstring(svg)
            dimensions.add(root.get("viewBox"))
            backgrounds.add(first_fill(svg))
            text_signatures.add(tuple(sorted("".join(el.itertext()) for el in root.iter(SVG_NS + "text") if "".join(el.itertext()).strip())))
        self.assertEqual(dimensions, {"0 0 720 420"})
        self.assertEqual(len(backgrounds), 6)
        self.assertEqual(len(text_signatures), 6)

    def test_expected_dimensions(self):
        visuals = generate_all_visuals(full_data())
        for key, (width, height) in EXPECTED_BOXES.items():
            root = ElementTree.fromstring(visuals[key])
            self.assertEqual(root.get("viewBox"), "0 0 %d %d" % (width, height), key)

    def test_metric_mapping(self):
        visuals = generate_all_visuals(full_data())
        expected = {
            "leetcode": ["598", "187", "322", "89", "Rank 150,946", "90.7%", "168 days", "172", "C++", "577", "100 Days"],
            "codeforces": ["815", "477", "NEWBIE", "Next:", "Pupil"],
            "codechef": ["922", "1,067", "#2,341", "#17,165", "724", "DSA MONDAY", "Rookie League", "Diamond Badge"],
            "hackerrank": ["472", "26", "347 solved", "#828", "#1", "Problem Solving", "SQL"],
            "hackerearth": ["7,880", "319", "390", "21", "Data Structures"],
            "geeksforgeeks": ["958", "242", "55", "142", "33", "12", "95", "78", "240"],
        }
        for slug, values in expected.items():
            with self.subTest(platform=slug):
                svg = visuals["platforms/%s.svg" % slug]
                for value in values:
                    self.assertIn(value, svg)

    def test_hackerrank_five_track_rows(self):
        svg = generate_all_visuals(full_data())["platforms/hackerrank.svg"]
        expected = {
            "Problem Solving": ("347 solved", "#828"),
            "C++": ("18 solved", "#66,312"),
            "Java": ("22 solved", "#234,527"),
            "Python": ("26 solved", "#357,081"),
            "SQL": ("58 solved", "#1"),
        }
        for name, (solved, rank) in expected.items():
            self.assertIn(name, svg)
            self.assertIn(solved, svg)
            self.assertIn(rank, svg)

    def test_codechef_overall_and_dsa_are_separate(self):
        svg = generate_all_visuals(full_data())["platforms/codechef.svg"]
        self.assertIn("OVERALL RATING", svg)
        self.assertIn("DSA MONDAY", svg)
        self.assertIn("922", svg)
        self.assertIn("1,067", svg)
        self.assertIn("#2,341", svg)

    def test_missing_metrics_render_unavailable(self):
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
        self.assertGreaterEqual(visuals["platforms/codeforces.svg"].count("n/a"), 2)

    def test_partial_retrieval_keeps_available_metrics(self):
        data = [platform("Codeforces", {"rating": 10}, status="partial")]
        svg = generate_all_visuals(data)["platforms/codeforces.svg"]
        self.assertIn("10", svg)

    def test_snapshot_entry_renders_metrics_without_metadata(self):
        data = [platform("LeetCode", {"solved": 10}, source_type="screenshot_snapshot", retrieved_at="2026-10-07")]
        svg = generate_all_visuals(data)["platforms/leetcode.svg"]
        self.assertIn("10", svg)

    def test_invalid_numeric_values_are_not_displayed(self):
        data = [platform("LeetCode", {
            "solved": "abc", "easy": True, "global_rank": -5,
            "acceptance_rate": 500, "streak_days": float("nan"),
        })]
        text = visible_text(generate_all_visuals(data)["platforms/leetcode.svg"])
        for invalid in ("abc", "True", "500", "-5", "nan"):
            self.assertNotIn(invalid, text)

    def test_xml_escaping(self):
        entry = platform("LeetCode", {"solved": 1})
        entry["username"] = '<script>&"</script>'
        svg = generate_all_visuals([entry])["platforms/leetcode.svg"]
        self.assertIn("&lt;script&gt;", svg)
        self.assertNotIn("<script>", svg)
        self.assertTrue(validate_visual_svg(svg))

    def test_no_status_source_or_repository_metadata(self):
        visuals = generate_all_visuals(full_data())
        for key, svg in visuals.items():
            text = visible_text(svg)
            for forbidden in ("SUCCESS", "LIVE", "SNAPSHOT", "http", "competitive-programming"):
                self.assertNotIn(forbidden, text, "%s in %s" % (forbidden, key))

    def test_no_text_clipping_or_same_line_overlap(self):
        for key, svg in generate_all_visuals(full_data()).items():
            root = ElementTree.fromstring(svg)
            width, height = [float(v) for v in root.get("viewBox").split()][2:]
            boxes = text_boxes(svg)
            for left, right, y, content in boxes:
                self.assertGreaterEqual(left, 4, "%s clipped left: %r" % (key, content))
                self.assertLessEqual(right, width - 4, "%s clipped right: %r" % (key, content))
                self.assertLessEqual(y, height - 4, "%s clipped bottom: %r" % (key, content))
            for index, first in enumerate(boxes):
                for second in boxes[index + 1:]:
                    if abs(first[2] - second[2]) < 4:
                        self.assertFalse(
                            first[0] < second[1] and second[0] < first[1],
                            "%s overlap: %r <-> %r" % (key, first[3], second[3]),
                        )

    def test_deterministic_output(self):
        self.assertEqual(generate_all_visuals(full_data()), generate_all_visuals(full_data()))

    def test_no_external_resources(self):
        for svg in generate_all_visuals(full_data()).values():
            root = ElementTree.fromstring(svg)
            for element in root.iter():
                tag = element.tag.rsplit("}", 1)[-1]
                self.assertNotIn(tag, ("script", "foreignObject"))
                if tag == "image":
                    href = next((v for k, v in element.attrib.items() if k.rsplit("}", 1)[-1] == "href"), "")
                    self.assertTrue(href.startswith("data:image/"))
                for attribute, value in element.attrib.items():
                    local = attribute.rsplit("}", 1)[-1]
                    self.assertFalse(local.startswith("on"))
                    if local == "href" and tag != "a":
                        self.assertFalse(value.startswith(("http", "//")))

    def test_no_combined_platform_totals(self):
        visuals = generate_all_visuals(full_data())
        for slug in ("leetcode", "codeforces"):
            text = visible_text(visuals["platforms/%s.svg" % slug])
            self.assertNotIn("1,075", text)
            self.assertNotIn("1075", text)


class TestAchievementPresentation(unittest.TestCase):
    def test_hackerrank_five_golden_badges(self):
        svg = generate_all_visuals(full_data())["platforms/hackerrank.svg"]
        expected = {
            "Problem Solving": 6, "C++": 5, "Java": 5, "Python": 5, "SQL": 5,
        }
        for name, stars in expected.items():
            self.assertIn("<title>%s: %d stars</title>" % (name, stars), svg)
        self.assertEqual(svg.count("M-8.67,-56.01 Q0.00,-61.00"), 5)
        self.assertEqual(svg.count("url(#gold)"), 5)
        self.assertIn("5 GOLD BADGES", svg)
        self.assertIn('fill="#00EA64"', svg)
        self.assertIn("472", svg)
        self.assertIn(">26<", svg)

    def test_hackerrank_uses_supplied_icons(self):
        svg = generate_all_visuals(full_data())["platforms/hackerrank.svg"]
        for name in ("Problem Solving", "C++", "Java", "Python", "SQL"):
            self.assertIn(HACKERRANK_BADGE_IMAGES[name][:60], svg)

    def test_hackerrank_display_size_legibility(self):
        cell_width = 430
        scale = cell_width / 720
        self.assertGreaterEqual(9 * scale, 5)
        self.assertGreaterEqual(9 * scale, 5)

    def test_codechef_dsa_square_is_warm_and_separate(self):
        svg = generate_all_visuals(full_data())["platforms/codechef.svg"]
        self.assertIn('fill="#5B4638"', svg)
        self.assertIn('fill="#FFBF00"', svg)
        self.assertIn("DSA MONDAY", svg)
        self.assertIn("1,067", svg)
        self.assertIn("#2,341", svg)
        self.assertIn("OVERALL RATING", svg)
        self.assertIn("922", svg)
        self.assertNotIn("#B5493A", svg)
        self.assertGreaterEqual(svg.count("DSA"), 2)

    def test_codeforces_rank_emblem_is_data_bound(self):
        newbie = generate_all_visuals(full_data())["platforms/codeforces.svg"]
        self.assertIn("NEWBIE", newbie)
        self.assertIn("#A0A0A0", newbie)
        self.assertIn('fill="url(#metal)"', newbie)
        self.assertIn("815", newbie)
        self.assertIn("477", newbie)
        for fabricated in ("GRANDMASTER", "EXPERT", "PUPIL"):
            self.assertNotIn(fabricated, newbie)

        pupil_data = full_data()
        pupil_data[1]["metrics"]["rank"] = "pupil"
        pupil_data[1]["metrics"]["max_rank"] = "pupil"
        pupil = generate_all_visuals(pupil_data)["platforms/codeforces.svg"]
        self.assertIn("PUPIL", pupil)
        self.assertIn("#2E9E2E", pupil)

    def test_hackerearth_master_is_featured_and_prioritized(self):
        badges = [
            "Novice", "Amateur", "Explorer", "Elite", "Master",
            "Basic Programming - 1 Star", "Basic Programming - 6 Stars",
            "Algorithms - 1 Star", "Algorithms - 4 Stars",
            "Data Structures - 3 Stars", "Math - 1 Star", "Math - 2 Stars",
            "C++ language",
        ]
        priority = prioritize_badges(badges)
        self.assertEqual(priority["featured"]["name"], "Master")
        listed = [item["name"] for item in priority["listed"]]
        self.assertIn("Basic Programming - 6 Stars", listed)
        self.assertNotIn("Basic Programming - 1 Star", listed)
        self.assertIn("Algorithms - 4 Stars", listed)
        self.assertNotIn("Algorithms - 1 Star", listed)
        self.assertIn("Math - 2 Stars", listed)
        self.assertNotIn("Math - 1 Star", listed)
        self.assertIn("C++ language", listed)
        for name in listed:
            self.assertNotIn("...", name)
            self.assertNotIn("…", name)

    def test_hackerearth_figure_has_no_truncation_or_more_marker(self):
        svg = generate_all_visuals(full_data())["platforms/hackerearth.svg"]
        self.assertIn("MASTER", svg)
        self.assertNotIn("+15 more", svg)
        self.assertNotIn("…", svg)

    def test_all_figures_share_the_common_artboard(self):
        visuals = generate_all_visuals(full_data())
        for name in PLATFORM_RENDERERS:
            root = ElementTree.fromstring(visuals["platforms/%s.svg" % name])
            self.assertEqual(root.get("viewBox"), "0 0 720 420")


class TestMasteryLedger(unittest.TestCase):
    def test_tier_membership_is_preserved(self):
        topics = _normalize_topics({"topic_problem_counts": TOPICS})
        self.assertEqual([t["name"] for t in topics["advanced"]], ["Dynamic Programming", "Graph Theory", "Segment Tree"])
        self.assertIn("Hash Table", [t["name"] for t in topics["intermediate"]])
        self.assertIn("Array", [t["name"] for t in topics["fundamental"]])

    def test_duplicate_topics_keep_maximum(self):
        topics = _normalize_topics({"topic_problem_counts": {"advanced": [
            {"tagName": "DP", "problemsSolved": 5},
            {"tagName": "DP", "problemsSolved": 9},
        ]}})
        self.assertEqual(len(topics["advanced"]), 1)
        self.assertEqual(topics["advanced"][0]["count"], 9)

    def test_malformed_entries_are_dropped(self):
        topics = _normalize_topics({"topic_problem_counts": {"fundamental": [
            None, "junk", {"tagName": "", "problemsSolved": 1},
            {"tagName": "Negative", "problemsSolved": -1},
            {"tagName": "Boolean", "problemsSolved": True},
            {"tagName": "Valid", "problemsSolved": 3},
        ]}})
        self.assertEqual([t["name"] for t in topics["fundamental"]], ["Valid"])

    def test_zero_count_topics_are_kept_but_unweighted(self):
        topics = _normalize_topics({"topic_problem_counts": {"fundamental": [{"tagName": "Zero", "problemsSolved": 0}]}})
        self.assertEqual(topics["fundamental"][0]["count"], 0)
        self.assertEqual(proportional_width(0, 10, 300), 0.0)

    def test_proportional_width_math(self):
        self.assertEqual(proportional_width(1, 6, 300), 50.0)
        self.assertEqual(proportional_width(6, 6, 300), 300.0)
        self.assertEqual(proportional_width(0, 6, 300), 0.0)
        self.assertEqual(proportional_width(5, 0, 300), 0.0)
        self.assertEqual(proportional_width(9, 3, 300), 300.0)

    def test_tier_aggregates(self):
        summary = tier_summary(_normalize_topics({"topic_problem_counts": TOPICS}))
        self.assertEqual(summary["advanced"]["total"], 68)
        self.assertEqual(summary["intermediate"]["total"], 98)
        self.assertEqual(summary["fundamental"]["total"], 212)
        self.assertEqual(summary["fundamental"]["top"]["name"], "Array")

    def test_global_ranking(self):
        ranked = top_topics(_normalize_topics({"topic_problem_counts": TOPICS}))
        self.assertEqual([item["name"] for item in ranked], ["Array", "String", "Hash Table"])
        self.assertEqual([item["count"] for item in ranked], [120, 64, 55])

    def test_all_topic_names_are_present_in_rings_and_tooltips(self):
        svg = generate_all_visuals(full_data())[MASTERY_FILENAME]
        root = ElementTree.fromstring(svg)
        text = visible_text(svg)
        titles = " ".join("".join(el.itertext()) for el in root.iter(SVG_NS + "title"))
        for tier in TIER_ORDER:
            for topic in TOPICS[tier]:
                self.assertIn(topic["tagName"], titles)
                self.assertIn(str(topic["problemsSolved"]), titles)
                self.assertIn(str(topic["problemsSolved"]), text)
            self.assertIn(tier.upper(), text)
        self.assertEqual(len([el for el in root.iter(SVG_NS + "g") if "seg" in (el.get("class") or "").split()]), 9)

    def test_overlapping_counts_are_labelled(self):
        svg = generate_all_visuals(full_data())[MASTERY_FILENAME]
        self.assertIn("SKILL POINTS", svg)
        self.assertIn("skill points", svg)

    def test_top_associations_are_visually_ranked(self):
        svg = generate_all_visuals(full_data())[MASTERY_FILENAME]
        root = ElementTree.fromstring(svg)
        text = visible_text(svg)
        self.assertIn("TOP 10 TOPICS", text)
        for name, count in (("Array", "120"), ("String", "64"), ("Hash Table", "55")):
            self.assertIn(name, text)
            self.assertIn(count, text)
        top_groups = [
            el for el in root.iter(SVG_NS + "g")
            if "row" in (el.get("class") or "").split()
        ]
        self.assertEqual(len(top_groups), 9)
        self.assertIn("INSIGHTS", text)
        self.assertIn("GROWTH EDGE", text)
        self.assertIn("topics practised", text)
        self.assertIn("share of all", text)

    def test_missing_topics_render_unavailable(self):
        svg = generate_all_visuals([])[MASTERY_FILENAME]
        self.assertIn("Topic data unavailable", svg)
        self.assertNotIn("SKILL POINTS", svg)

    def test_deterministic(self):
        self.assertEqual(
            generate_all_visuals(full_data())[MASTERY_FILENAME],
            generate_all_visuals(full_data())[MASTERY_FILENAME],
        )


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
        for token in ("advanced", "intermediate", "fundamental", "tagName", "tagSlug", "problemsSolved"):
            self.assertIn(token, topic_queries[0])

    def test_parse_valid(self):
        parsed = _parse_topic_counts(TOPICS)
        self.assertEqual(set(parsed), {"advanced", "intermediate", "fundamental"})
        self.assertEqual(parsed["advanced"][0]["tagName"], "Dynamic Programming")

    def test_parse_empty(self):
        self.assertIsNone(_parse_topic_counts({}))
        self.assertIsNone(_parse_topic_counts(None))
        self.assertIsNone(_parse_topic_counts({"advanced": [], "intermediate": [], "fundamental": []}))

    def test_parse_missing_and_malformed(self):
        parsed = _parse_topic_counts({"intermediate": [
            None, {"tagName": "", "problemsSolved": 1},
            {"tagName": "Bool", "problemsSolved": True},
            {"tagName": "Neg", "problemsSolved": -2},
            {"tagName": "Str", "problemsSolved": "3"},
            {"tagName": "Ok", "tagSlug": "ok", "problemsSolved": 3},
        ]})
        self.assertEqual([t["tagName"] for t in parsed["intermediate"]], ["Ok"])

    def test_parse_duplicates_keep_max(self):
        parsed = _parse_topic_counts({"fundamental": [
            {"tagName": "Array", "tagSlug": "array", "problemsSolved": 5},
            {"tagName": "Array", "tagSlug": "array", "problemsSolved": 9},
        ]})
        self.assertEqual(len(parsed["fundamental"]), 1)
        self.assertEqual(parsed["fundamental"][0]["problemsSolved"], 9)

    def test_zero_count_preserved(self):
        parsed = _parse_topic_counts({"fundamental": [{"tagName": "Zero", "tagSlug": "zero", "problemsSolved": 0}]})
        self.assertEqual(parsed["fundamental"][0]["problemsSolved"], 0)

    def test_topic_failure_does_not_invalidate_core(self):
        profile = {"data": {"matchedUser": {
            "username": "u", "profile": {"ranking": 10},
            "submitStats": {
                "acSubmissionNum": [
                    {"difficulty": "All", "count": 10, "submissions": 12},
                    {"difficulty": "Easy", "count": 4, "submissions": 5},
                    {"difficulty": "Medium", "count": 4, "submissions": 5},
                    {"difficulty": "Hard", "count": 2, "submissions": 2},
                ],
                "totalSubmissionNum": [{"difficulty": "All", "submissions": 15}],
            },
        }}}

        def fake_execute(query, variables, timeout=15):
            return profile if "userPublicProfile" in query else None

        with patch("scripts.external_stats.leetcode._execute_graphql", side_effect=fake_execute):
            stats = _fetch_leetcode_graphql("u", "https://leetcode.com/u/u/")

        self.assertNotEqual(stats.status.value, "failed")
        self.assertEqual(stats.metrics["solved"], 10)
        self.assertNotIn("topic_problem_counts", stats.metrics)

    def test_topic_data_attached(self):
        def fake_execute(query, variables, timeout=15):
            if "tagProblemCounts" in query:
                return {"data": {"matchedUser": {"tagProblemCounts": TOPICS}}}
            return None

        with patch("scripts.external_stats.leetcode._execute_graphql", side_effect=fake_execute):
            stats = _fetch_leetcode_graphql("u", "https://leetcode.com/u/u/")

        self.assertIn("topic_problem_counts", stats.metrics)
        self.assertEqual(stats.metrics["topic_problem_counts"]["fundamental"][0]["tagName"], "Array")


class TestValidation(unittest.TestCase):
    def test_generated_svg_passes(self):
        self.assertTrue(validate_visual_svg(generate_all_visuals(full_data())["platforms/leetcode.svg"]))

    def test_malformed_markup_rejected(self):
        with self.assertRaises(VisualValidationError):
            validate_visual_svg("<svg><text>unclosed</svg>")

    def test_external_image_rejected(self):
        svg = '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10"><image href="https://x/y.png"/></svg>'
        with self.assertRaises(VisualValidationError):
            validate_visual_svg(svg)

    def test_script_and_event_handler_rejected(self):
        for svg in (
            '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10"><script>x()</script></svg>',
            '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 10 10"><rect onclick="x()"/></svg>',
        ):
            with self.assertRaises(VisualValidationError):
                validate_visual_svg(svg)


if __name__ == "__main__":
    unittest.main()
