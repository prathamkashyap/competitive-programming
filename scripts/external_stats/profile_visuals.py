"""
Platform-native visual system for competitive programming profiles.

Generates six independently designed platform figures and one topic mastery
ledger from the generated external-statistics JSON contract. It never retrieves
platform data, never reads screenshots, and never combines solved counts across
platforms.

Usage:
    python3 -m scripts.external_stats.profile_visuals \
        --input docs/generated/external-stats.json \
        --output-dir docs/generated
"""

import argparse
import json
import math
import os
import re
import sys
import tempfile
from pathlib import Path
from typing import Any, Callable, Dict, List, Optional, Sequence, Tuple
from xml.etree import ElementTree
from xml.sax.saxutils import escape, quoteattr

from .hackerrank_skill_icons import SKILL_ICONS
from .platform_art import CODECHEF_DIAMOND
from .platform_logos import LOGO_COLORS, LOGO_PATHS, LOGO_VIEWBOX

SVG_NS = "http://www.w3.org/2000/svg"

IVORY = "#F5F2EC"
MUTED = "#8A8A90"
MONO = "ui-monospace, 'SFMono-Regular', Menlo, Consolas, monospace"
SANS = "'Segoe UI', 'Helvetica Neue', Arial, sans-serif"

TIER_COLORS = {
    "advanced": "#4ADE80",
    "intermediate": "#8B7BFF",
    "fundamental": "#FFA116",
}
TIER_ALT_COLORS = {
    "advanced": "#22C55E",
    "intermediate": "#705CF6",
    "fundamental": "#F07C0A",
}
TIER_ORDER = ("advanced", "intermediate", "fundamental")

_UNAVAILABLE_STATUSES = {"failed", "unavailable", "unconfigured"}


class VisualError(Exception):
    """Raised when visual generation cannot complete safely."""


class VisualValidationError(VisualError):
    """Raised when a generated SVG fails validation."""


# ---------------------------------------------------------------------------
# Low-level primitives
# ---------------------------------------------------------------------------


def _n(value: Any) -> str:
    number = float(value)
    if number.is_integer():
        return str(int(number))
    return ("%.2f" % number).rstrip("0").rstrip(".")


def _attrs(**values: Any) -> str:
    parts = []
    for key, value in values.items():
        if value is None:
            continue
        name = key.replace("_", "-")
        if isinstance(value, (int, float)) and not isinstance(value, bool):
            parts.append('%s="%s"' % (name, _n(value)))
        else:
            parts.append("%s=%s" % (name, quoteattr(str(value))))
    return " ".join(parts)


def _t(
    x: float,
    y: float,
    value: Any,
    size: float = 10,
    fill: str = IVORY,
    weight: Optional[int] = None,
    anchor: Optional[str] = None,
    family: Optional[str] = None,
    spacing: Optional[float] = None,
    opacity: Optional[float] = None,
) -> str:
    return "<text %s>%s</text>" % (
        _attrs(
            x=x, y=y, font_size=size, fill=fill, font_weight=weight,
            text_anchor=anchor, font_family=family, letter_spacing=spacing,
            opacity=opacity,
        ),
        escape(str(value)),
    )


def _link(
    x: float, y: float, href: str, value: str, size: float = 10,
    fill: str = MUTED, family: Optional[str] = None,
) -> str:
    return '<text %s><a href=%s>%s</a></text>' % (
        _attrs(x=x, y=y, font_size=size, fill=fill, font_family=family),
        quoteattr(href),
        escape(value),
    )


def _r(
    x: float, y: float, width: float, height: float, fill: str,
    rx: Optional[float] = None, stroke: Optional[str] = None,
    stroke_width: Optional[float] = None, opacity: Optional[float] = None,
) -> str:
    return "<rect %s/>" % _attrs(
        x=x, y=y, width=max(0.0, width), height=max(0.0, height),
        fill=fill, rx=rx, stroke=stroke, stroke_width=stroke_width, opacity=opacity,
    )


def _c(
    cx: float, cy: float, radius: float, fill: str,
    opacity: Optional[float] = None, stroke: Optional[str] = None,
    stroke_width: Optional[float] = None,
) -> str:
    return "<circle %s/>" % _attrs(
        cx=cx, cy=cy, r=max(0.0, radius), fill=fill, opacity=opacity,
        stroke=stroke, stroke_width=stroke_width,
    )


def _l(
    x1: float, y1: float, x2: float, y2: float,
    stroke: str, stroke_width: float = 1, opacity: Optional[float] = None,
) -> str:
    return "<line %s/>" % _attrs(
        x1=x1, y1=y1, x2=x2, y2=y2, stroke=stroke,
        stroke_width=stroke_width, opacity=opacity,
    )


def _p(
    d: str, fill: str, stroke: Optional[str] = None,
    stroke_width: Optional[float] = None, opacity: Optional[float] = None,
    linecap: Optional[str] = None, linejoin: Optional[str] = None,
) -> str:
    return "<path %s/>" % _attrs(
        d=d, fill=fill, stroke=stroke, stroke_width=stroke_width,
        opacity=opacity, stroke_linecap=linecap, stroke_linejoin=linejoin,
    )


def _logo(slug: str, x: float, y: float, size: float, color: Optional[str] = None) -> str:
    path = LOGO_PATHS.get(slug)
    if not path:
        return ""
    scale = size / LOGO_VIEWBOX
    return '<g transform="translate(%s %s) scale(%s)"><path d=%s fill=%s/></g>' % (
        _n(x), _n(y), _n(scale), quoteattr(path),
        quoteattr(color or LOGO_COLORS.get(slug, IVORY)),
    )


def _star(cx: float, cy: float, size: float = 5, fill: str = "#D6B36A") -> str:
    points = []
    for index in range(10):
        radius = size if index % 2 == 0 else size * 0.42
        angle = math.radians(-90 + index * 36)
        points.append("%s,%s" % (_n(cx + radius * math.cos(angle)), _n(cy + radius * math.sin(angle))))
    return _p("M%s Z" % " L".join(points), fill)


def _diamond(cx: float, cy: float, size: float, fill: str) -> str:
    return _p(
        "M%s,%s L%s,%s L%s,%s L%s,%s Z"
        % (
            _n(cx), _n(cy - size), _n(cx + size), _n(cy),
            _n(cx), _n(cy + size), _n(cx - size), _n(cy),
        ),
        fill,
    )


def _doc(
    width: int, height: int, title: str, description: str,
    body: Sequence[str], defs: str = "",
) -> str:
    return (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<svg xmlns="%s" viewBox="0 0 %d %d" width="%d" height="%d" role="img" aria-labelledby="t d">\n'
        "<title id=\"t\">%s</title>\n<desc id=\"d\">%s</desc>\n%s\n%s\n</svg>\n"
        % (
            SVG_NS, width, height, width, height,
            escape(title), escape(description), defs, "\n".join(body),
        )
    )


# ---------------------------------------------------------------------------
# Data helpers
# ---------------------------------------------------------------------------


def _entry(data: Sequence[Any], name: str) -> Optional[Dict[str, Any]]:
    wanted = name.strip().lower()
    for item in data:
        if isinstance(item, dict) and str(item.get("platform", "")).strip().lower() == wanted:
            return item
    return None


def _metrics(entry: Optional[Dict[str, Any]]) -> Dict[str, Any]:
    if not isinstance(entry, dict):
        return {}
    value = entry.get("metrics")
    return value if isinstance(value, dict) else {}


def _has_data(entry: Optional[Dict[str, Any]]) -> bool:
    if not isinstance(entry, dict):
        return False
    if str(entry.get("status") or "").lower() in _UNAVAILABLE_STATUSES:
        return False
    return bool(_metrics(entry))


def _number(value: Any, minimum: Optional[float] = None) -> Optional[float]:
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        return None
    number = float(value)
    if not math.isfinite(number):
        return None
    if minimum is not None and number < minimum:
        return None
    return number


def _integer(value: Any, minimum: Optional[float] = 0) -> Optional[int]:
    number = _number(value, minimum=minimum)
    return None if number is None else int(round(number))


def _display(
    value: Any, minimum: Optional[float] = None,
    maximum: Optional[float] = None, decimals: Optional[int] = None,
) -> Optional[str]:
    number = _number(value, minimum=minimum)
    if number is None or (maximum is not None and number > maximum):
        return None
    if decimals is not None:
        return ("%." + str(decimals) + "f") % number
    if number.is_integer():
        return "{:,}".format(int(number))
    return ("%.2f" % number).rstrip("0").rstrip(".")


def _display_int(value: Any, minimum: Optional[float] = 0) -> Optional[str]:
    number = _integer(value, minimum=minimum)
    return None if number is None else "{:,}".format(number)


def _truncate(value: Any, limit: int) -> str:
    text = str(value)
    return text if len(text) <= limit else text[: limit - 1].rstrip() + "…"


def _identity(entry: Optional[Dict[str, Any]], x: float, y: float) -> List[str]:
    """Linked handle only: no printed URL, status or source metadata."""
    username = (entry or {}).get("username")
    profile_url = (entry or {}).get("profile_url")
    handle = "@%s" % username if username else "handle unavailable"
    if isinstance(profile_url, str) and profile_url:
        return [_link(x, y, profile_url, handle, size=9.5, family=MONO)]
    return [_t(x, y, handle, size=9.5, fill=MUTED, family=MONO)]


def _unavailable(entry: Optional[Dict[str, Any]], platform: str, x: float, y: float) -> List[str]:
    del entry
    return [
        _t(x, y, "No %s statistics available" % platform, size=15, fill=MUTED, family=SANS),
        _t(x, y + 22, "Metrics are shown only when the generated data provides them.", size=9, fill=MUTED),
    ]


# ---------------------------------------------------------------------------
# LeetCode - warm ink editorial
# ---------------------------------------------------------------------------


def _render_leetcode(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, PANEL = "#0C0A07", "#151109"
    ORANGE, CREAM, MUTED_DARK, DIM = "#FFA116", "#F5F2EC", "#8A7A63", "#3A2E1E"

    defs = """<defs>
  <radialGradient id="lc-glow" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="#FFA116" stop-opacity="0.20"/>
    <stop offset="1" stop-color="#FFA116" stop-opacity="0"/>
  </radialGradient>
</defs>"""

    body = [
        _r(0, 0, W, H, BG, rx=18),
        _c(560, 40, 180, "url(#lc-glow)"),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=18, stroke="#2A2114", stroke_width=1),
        _logo("leetcode", 40, 34, 26, ORANGE),
        _t(76, 55, "LeetCode", size=20, fill=CREAM, weight=700),
        _t(40, 82, "@prathamkashyap", size=9.5, fill=MUTED_DARK, family=MONO),
    ]

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "LeetCode", 40, 210)
        return W, H, _doc(W, H, "LeetCode profile figure", "LeetCode statistics unavailable.", body, defs)

    solved = _integer(metrics.get("solved"))
    easy = _integer(metrics.get("easy"))
    medium = _integer(metrics.get("medium"))
    hard = _integer(metrics.get("hard"))
    rank = _display_int(metrics.get("global_rank"))
    acceptance = _display(metrics.get("acceptance_rate"), 0, 100, 1)
    streak = _integer(metrics.get("streak_days"))
    active_days = _integer(metrics.get("total_active_days"))
    badges = _integer(metrics.get("badges_count"))
    active_badge = metrics.get("active_badge")

    body.append(_t(680, 48, badges if badges is not None else "n/a", size=18, fill=ORANGE, anchor="end", weight=700))
    body.append(_t(680, 62, "BADGES", size=7, fill=MUTED_DARK, anchor="end", spacing=1.6))
    body.append(_t(680, 80, _truncate(active_badge, 30) if active_badge else "no active badge", size=7.8, fill=CREAM, anchor="end"))

    if solved is not None:
        body.append(_t(40, 196, "{:,}".format(solved), size=104, fill=CREAM, weight=700))
        body.append(_t(44, 220, "PROBLEMS SOLVED", size=8.5, fill=ORANGE, spacing=2.4, weight=700))
    else:
        body.append(_t(40, 196, "n/a", size=104, fill=MUTED_DARK, weight=700))
        body.append(_t(44, 220, "PROBLEMS SOLVED - UNAVAILABLE", size=8.5, fill=MUTED_DARK, spacing=1.4))

    columns = (("EASY", easy, "#FFD08A"), ("MEDIUM", medium, ORANGE), ("HARD", hard, "#C97A0F"))
    valid = [value for _, value, _ in columns if value is not None]
    maximum = max(valid) if valid else 0
    base_y, track_top, track_h = 300.0, 130.0, 170.0
    for index, (label, value, color) in enumerate(columns):
        x = 456 + index * 76
        body.append(_r(x, track_top, 52, track_h, "#1B140B", rx=4, stroke="#2A2114", stroke_width=1))
        if value is not None and maximum > 0:
            height = track_h * value / maximum
            body.append(_r(x, base_y - height, 52, height, color, rx=4, opacity=0.92))
        body.append(_t(x + 26, base_y + 18, label, size=7.5, fill=MUTED_DARK, anchor="middle", spacing=1.2))
        body.append(_t(x + 26, track_top - 8, "{:,}".format(value) if value is not None else "n/a", size=11, fill=CREAM, anchor="middle", weight=700))

    languages = metrics.get("languages")
    items: List[Tuple[str, int]] = []
    if isinstance(languages, dict):
        for name, count in languages.items():
            parsed = _integer(count)
            if parsed is not None:
                items.append((str(name), parsed))
    items.sort(key=lambda item: (-item[1], item[0]))

    body.append(_l(40, 340, 680, 340, DIM, 1))
    if items:
        body.append(_t(40, 362, " · ".join("%s %s" % (name, "{:,}".format(count)) for name, count in items), size=9, fill=CREAM))
    else:
        body.append(_t(40, 362, "language distribution unavailable", size=9, fill=MUTED_DARK))

    inline = []
    if rank:
        inline.append("RANK #%s" % rank)
    if acceptance:
        inline.append("ACCEPTANCE %s%%" % acceptance)
    if streak is not None:
        inline.append("STREAK %sd" % streak)
    if active_days is not None:
        inline.append("ACTIVE %sd" % active_days)
    body.append(_t(40, 390, "   ·   ".join(inline) if inline else "activity metrics unavailable", size=8.5, fill=MUTED_DARK, spacing=0.6))

    return W, H, _doc(W, H, "LeetCode profile figure", "LeetCode solved totals, difficulty skyline, languages and activity.", body, defs)


# ---------------------------------------------------------------------------
# Codeforces - wide scoreboard banner
# ---------------------------------------------------------------------------


CODEFORCES_RANK_COLORS = {
    "unrated": "#000000",
    "newbie": "#808080",
    "pupil": "#008000",
    "specialist": "#03A89E",
    "expert": "#0000FF",
    "candidate master": "#AA00AA",
    "master": "#FF8C00",
    "international master": "#FF8C00",
    "grandmaster": "#FF0000",
    "international grandmaster": "#FF0000",
    "legendary grandmaster": "#FF0000",
}


def _hexagon_path(cx: float, cy: float, radius: float) -> str:
    points = []
    for index in range(6):
        angle = math.radians(-90 + index * 60)
        points.append("%s,%s" % (_n(cx + radius * math.cos(angle)), _n(cy + radius * math.sin(angle))))
    return "M%s Z" % " L".join(points)


def _render_codeforces(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, BLUE, RED = "#0B1623", "#1F8ACB", "#E63946"
    IVORY, MUTED_CF, GHOST = "#F5F2EC", "#7E93A8", "#22374B"

    body = [
        _r(0, 0, W, H, BG, rx=16),
        _p("M0 420 L720 40 L720 420 Z", "#0E1D2C"),
        _p("M470 0 L500 0 L300 420 L270 420 Z", BLUE, opacity=0.10),
        _p("M500 0 L516 0 L316 420 L300 420 Z", RED, opacity=0.08),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=16, stroke="#22374B", stroke_width=1),
        _logo("codeforces", 40, 28, 26, BLUE),
        _t(74, 49, "Codeforces", size=18, fill=IVORY, weight=700),
    ]
    body += _identity(entry, 40, 74)

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "Codeforces", 40, 190)
        return W, H, _doc(W, H, "Codeforces profile figure", "Codeforces statistics unavailable.", body)

    rating = _display_int(metrics.get("rating"))
    max_rating = _display_int(metrics.get("max_rating"))
    rank = metrics.get("rank")
    max_rank = metrics.get("max_rank")
    solved = _display_int(metrics.get("solved"))
    rank_color = CODEFORCES_RANK_COLORS.get(str(rank or "").lower(), "#808080")

    if rating:
        body.append(_t(40, 240, rating, size=112, fill=IVORY, weight=700))
        body.append(_t(44, 264, "CURRENT RATING", size=8.5, fill=BLUE, spacing=2.4, weight=700))
    else:
        body.append(_t(40, 240, "n/a", size=112, fill=MUTED_CF, weight=700))
        body.append(_t(44, 264, "CURRENT RATING - UNAVAILABLE", size=8.5, fill=MUTED_CF, spacing=1.4))

    emblem_x, emblem_y = 360.0, 205.0
    rank_text = str(rank).upper() if rank else "UNRATED"
    body.append(_p(_hexagon_path(emblem_x, emblem_y, 78), "#0E1D2C", stroke=rank_color, stroke_width=2.0))
    body.append(_p(_hexagon_path(emblem_x, emblem_y, 66), rank_color, opacity=0.14))
    body.append(_p(_hexagon_path(emblem_x, emblem_y, 66), "none", stroke=rank_color, stroke_width=0.8, opacity=0.85))
    body.append(_p(
        "M%s 232 Q%s 266 %s 266 Q%s 266 %s 232"
        % (_n(emblem_x - 54), _n(emblem_x - 30), _n(emblem_x), _n(emblem_x + 30), _n(emblem_x + 54)),
        "none", stroke=rank_color, stroke_width=1.2, opacity=0.75,
    ))
    for leaf_x, leaf_y in ((emblem_x - 40, 246), (emblem_x - 20, 258), (emblem_x + 20, 258), (emblem_x + 40, 246)):
        body.append(_diamond(leaf_x, leaf_y, 2.6, rank_color))
    body.append(_t(emblem_x, emblem_y - 12, rank_text, size=15, fill=rank_color, anchor="middle", spacing=2.0, weight=700))
    body.append(_t(emblem_x, emblem_y + 8, "CURRENT RANK", size=6.8, fill=MUTED_CF, anchor="middle", spacing=1.2))
    body.append(_diamond(emblem_x, emblem_y + 27, 4.2, rank_color))

    body.append(_t(680, 150, max_rating or "n/a", size=64, fill=GHOST, anchor="end", weight=700))
    body.append(_t(680, 170, "MAXIMUM RATING", size=8, fill=MUTED_CF, anchor="end", spacing=1.6))
    body.append(_t(680, 190, "MAX RANK %s" % (str(max_rank).upper() if max_rank else "N/A"), size=7.5, fill=MUTED_CF, anchor="end", spacing=1.0))

    body.append(_l(520, 250, 680, 250, "#22374B", 1))
    if solved:
        body.append(_t(680, 330, solved, size=52, fill=IVORY, anchor="end", weight=700))
        body.append(_t(680, 350, "PROBLEMS SOLVED", size=8, fill=BLUE, anchor="end", spacing=1.8))
    else:
        body.append(_t(680, 330, "n/a", size=52, fill=MUTED_CF, anchor="end", weight=700))
        body.append(_t(680, 350, "PROBLEMS SOLVED - UNAVAILABLE", size=8, fill=MUTED_CF, anchor="end"))

    return W, H, _doc(W, H, "Codeforces profile figure", "Codeforces rating, rank and solved statistics.", body)


# ---------------------------------------------------------------------------
# CodeChef - warm vertical menu card
# ---------------------------------------------------------------------------


def _render_codechef(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, PANEL = "#0F0C09", "#181310"
    AMBER, CREAM, MUTED_CC = "#D99A4E", "#F6EFE2", "#8E7E6A"

    defs = """<defs>
  <radialGradient id="cc-glow" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="#D99A4E" stop-opacity="0.18"/>
    <stop offset="1" stop-color="#D99A4E" stop-opacity="0"/>
  </radialGradient>
</defs>"""

    body = [
        _r(0, 0, W, H, BG, rx=18),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=18, stroke="#2E2316", stroke_width=1),
        _logo("codechef", 36, 28, 26, AMBER),
        _t(70, 49, "CodeChef", size=18, fill=CREAM, weight=700),
    ]
    body += _identity(entry, 36, 74)

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "CodeChef", 36, 200)
        return W, H, _doc(W, H, "CodeChef profile figure", "CodeChef statistics unavailable.", body, defs)

    rating = _display_int(metrics.get("rating"))
    max_rating = _display_int(metrics.get("max_rating"))
    stars = _integer(metrics.get("stars"))
    league = metrics.get("league")
    global_rank = _display_int(metrics.get("global_rank"))
    solved = _display_int(metrics.get("solved"))
    dsa_rating = _display_int(metrics.get("dsa_rating"))
    dsa_rank = _display_int(metrics.get("dsa_global_rank"))
    badges = metrics.get("badges")
    badges = [str(item) for item in badges if isinstance(item, str)] if isinstance(badges, list) else []

    body.append(_c(196, 226, 150, "url(#cc-glow)"))
    body.append(_t(40, 216, rating or "n/a", size=96, fill=CREAM, weight=700))
    body.append(_t(44, 240, "OVERALL RATING", size=8.5, fill=AMBER, spacing=2.4, weight=700))
    body.append(_t(44, 262, "MAX %s" % (max_rating or "n/a"), size=9, fill=MUTED_CC))

    if stars is not None and stars > 0:
        for index in range(min(stars, 7)):
            body.append(_star(46 + index * 15, 284, 5.4, AMBER))
        body.append(_t(46 + min(stars, 7) * 15, 288, "%d STAR" % stars, size=8.5, fill=MUTED_CC, spacing=1.0))
    else:
        body.append(_t(40, 288, "unrated", size=9, fill=MUTED_CC))

    if league:
        body.append(_r(40, 302, 138, 20, "none", rx=10, stroke=AMBER, stroke_width=1))
        body.append(_t(109, 316, str(league).upper(), size=7.2, fill=AMBER, anchor="middle", spacing=0.8))

    body.append(_l(350, 140, 350, 300, "#2E2316", 1, 0.7))

    dsa_gold = "#E8B04B"
    sq_x, sq_y, sq_w, sq_h = 420.0, 108.0, 208.0, 188.0
    skew = 22.0
    sq_cx = sq_x + sq_w / 2
    body.append(_p(
        "M%s,%s L%s,%s L%s,%s L%s,%s Z"
        % (_n(sq_x + skew), _n(sq_y), _n(sq_x + sq_w), _n(sq_y),
           _n(sq_x + sq_w - skew), _n(sq_y + sq_h), _n(sq_x), _n(sq_y + sq_h)),
        "#241A0E", stroke=dsa_gold, stroke_width=1.3,
    ))
    body.append(_p(
        "M%s,%s L%s,%s L%s,%s L%s,%s Z"
        % (_n(sq_x + skew + 8), _n(sq_y + 8), _n(sq_x + sq_w - 8), _n(sq_y + 8),
           _n(sq_x + sq_w - skew - 8), _n(sq_y + sq_h - 8), _n(sq_x + 8), _n(sq_y + sq_h - 8)),
        "none", stroke="#6B4E1F", stroke_width=1,
    ))
    body.append(
        '<svg x="%s" y="%s" width="28" height="28" viewBox="0 0 44 44">%s</svg>'
        % (_n(sq_x + 18), _n(sq_y + 16), CODECHEF_DIAMOND)
    )
    body.append(_t(sq_cx + 16, sq_y + 32, "DSA MONDAY", size=8.2, fill=dsa_gold, anchor="middle", spacing=2.0, weight=700))
    body.append(_l(sq_x + 28, sq_y + 46, sq_x + sq_w - 30, sq_y + 46, "#6B4E1F", 1, 0.8))
    body.append(_t(sq_cx, sq_y + 108, dsa_rating or "n/a", size=42, fill=CREAM, anchor="middle", weight=700))
    body.append(_t(sq_cx, sq_y + 130, "DSA RATING", size=7.4, fill=MUTED_CC, anchor="middle", spacing=1.2))
    body.append(_t(sq_cx, sq_y + 160, "#%s" % dsa_rank if dsa_rank else "rank n/a", size=11.5, fill=dsa_gold, anchor="middle", weight=700))

    body.append(_l(40, 340, 680, 340, "#3A2A18", 1))
    body.append(_t(40, 362, "GLOBAL RANK", size=7.2, fill=MUTED_CC, spacing=1.4))
    body.append(_t(40, 384, "#%s" % global_rank if global_rank else "n/a", size=17, fill=CREAM))
    body.append(_t(220, 362, "PROBLEMS SOLVED", size=7.2, fill=MUTED_CC, spacing=1.4))
    body.append(_t(220, 384, solved or "n/a", size=17, fill=CREAM))
    body.append(_t(400, 362, "EARNED BADGES", size=7.2, fill=MUTED_CC, spacing=1.4))
    if badges:
        for index, badge in enumerate(badges[:2]):
            y = 382 + index * 17
            body.append(_diamond(404, y - 3, 2.6, AMBER))
            body.append(_t(414, y, _truncate(badge, 36), size=8.4, fill=CREAM))
    else:
        body.append(_t(400, 382, "none listed", size=8.4, fill=MUTED_CC))

    return W, H, _doc(W, H, "CodeChef profile figure", "CodeChef overall and DSA ratings, ranks, solved count and badges.", body, defs)


# ---------------------------------------------------------------------------
# HackerRank - green signal board
# ---------------------------------------------------------------------------


def _skill_icon(name: str, cx: float, cy: float, size: float) -> str:
    icon = SKILL_ICONS.get(name)
    if not icon:
        return ""
    box = [float(value) for value in icon["viewBox"].split()]
    scale = size / box[3] if box[3] else 1.0
    width = box[2] * scale
    return '<g transform="translate(%s %s) scale(%s)">%s</g>' % (
        _n(cx - width / 2), _n(cy - size / 2), _n(scale), icon["content"],
    )


HACKERRANK_HEX_PATH = (
    "M150 9 C160 9 169 13 179 19 L267 71 C282 80 291 95 291 112 "
    "L291 188 C291 205 282 220 267 229 L179 281 C161 292 139 292 121 281 "
    "L33 229 C18 220 9 205 9 188 L9 112 C9 95 18 80 33 71 "
    "L121 19 C131 13 140 9 150 9 Z"
)
HACKERRANK_HEX_INNER_PATH = (
    "M150 16 C158 16 166 20 175 25 L261 76 C273 83 284 97 284 112 "
    "L284 188 C284 202 276 215 261 223 L175 275 C159 284 141 284 125 275 "
    "L39 223 C24 215 16 202 16 188 L16 112 C16 97 27 83 39 76 "
    "L125 25 C134 20 142 16 150 16 Z"
)
_HACKERRANK_HEX_HIGHLIGHT = "M34 75 L125 22 M266 75 L175 22"
_HACKERRANK_HEX_GLOW = "M31 76 Q150 5 269 76 L269 106 Q150 55 31 106 Z"
_HEX_SCALE = 0.44


def _earned_badge(
    name: str,
    stars: Optional[int],
    solved: Optional[str],
    rank: Optional[str],
    x: float,
    y: float,
) -> List[str]:
    center = x + 66
    lines = [
        '<g transform="translate(%s %s) scale(%s)">' % (_n(x), _n(y), _n(_HEX_SCALE)),
        "<title>%s: %s</title>" % (
            escape(name),
            "%d stars" % stars if stars is not None else "star level unavailable",
        ),
        _p(HACKERRANK_HEX_PATH, "url(#hr-gold)", stroke="#B9850A", stroke_width=3.5),
        _p(HACKERRANK_HEX_INNER_PATH, "none", stroke="#FFF2A6", stroke_width=2, opacity=0.82),
        _p(_HACKERRANK_HEX_HIGHLIGHT, "none", stroke="#FFF8C9", stroke_width=1.2, opacity=0.26),
        _p(_HACKERRANK_HEX_GLOW, "url(#hr-inner)", opacity=0.55),
        "</g>",
    ]
    lines.append(_skill_icon(name, center, y + 42, 22))
    lines.append(_t(center, y + 87, name, size=9, fill="#263344", anchor="middle", weight=700))

    if stars is None:
        lines.append(_t(center, y + 104, "unrated", size=7, fill="#6B4E1F", anchor="middle"))
    elif stars == 0:
        lines.append(_t(center, y + 104, "no stars", size=7, fill="#6B4E1F", anchor="middle"))
    else:
        spacing = 9.0
        start_x = center - (stars - 1) * spacing / 2
        for index in range(stars):
            lines.append(_star(start_x + index * spacing, y + 101, 3.6, "#263344"))
        lines.append(_t(center, y + 117, "%d stars" % stars, size=6.5, fill="#6B4E1F", anchor="middle"))

    detail = []
    if solved:
        detail.append("%s solved" % solved)
    if rank:
        detail.append("#%s" % rank)
    if detail:
        lines.append(_t(center, y + 145, " · ".join(detail), size=6.4, fill="#7C9A88", anchor="middle"))

    return lines


def _render_hackerrank(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, PANEL = "#06120C", "#0B1B12"
    GREEN, CREAM, MUTED_HR = "#00EA64", "#F5F2EC", "#7C9A88"

    defs = """<defs>
  <linearGradient id="hr-gold" x1="0" y1="0" x2="0" y2="1">
    <stop offset="0" stop-color="#FFE45C"/>
    <stop offset="0.48" stop-color="#FFD43B"/>
    <stop offset="1" stop-color="#F5C52D"/>
  </linearGradient>
  <linearGradient id="hr-inner" x1="0" y1="0" x2="0" y2="1">
    <stop offset="0" stop-color="#FFF3A0" stop-opacity="0.35"/>
    <stop offset="1" stop-color="#FFF3A0" stop-opacity="0"/>
  </linearGradient>
  <radialGradient id="hr-glow" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="#00EA64" stop-opacity="0.16"/>
    <stop offset="1" stop-color="#00EA64" stop-opacity="0"/>
  </radialGradient>
</defs>"""

    body = [
        _r(0, 0, W, H, BG, rx=16),
        _c(180, 90, 220, "url(#hr-glow)"),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=16, stroke="#15321F", stroke_width=1),
        # Brand-green square with the HackerRank mark in white: a white plate
        # sits under the green logo path, so only the letter cut-outs stay white.
        _r(36, 24, 36, 36, GREEN, rx=8),
        _r(41, 29, 26, 26, "#FFFFFF"),
        _logo("hackerrank", 41, 29, 26, GREEN),
        _t(84, 48, "HackerRank", size=18, fill=CREAM, weight=700),
    ]
    body += _identity(entry, 36, 80)

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "HackerRank", 36, 200)
        return W, H, _doc(W, H, "HackerRank profile figure", "HackerRank statistics unavailable.", body, defs)

    challenges = _display_int(metrics.get("total_challenges_solved"))
    total_stars = _display_int(metrics.get("total_stars"))
    skill_badges = metrics.get("skill_badges") if isinstance(metrics.get("skill_badges"), dict) else {}

    body.append(_t(36, 164, challenges or "n/a", size=54, fill=CREAM, weight=700))
    body.append(_t(40, 184, "CHALLENGES SOLVED", size=8, fill=GREEN, spacing=2.0, weight=700))

    body.append(_star(256, 148, 8, "#D9A93F"))
    body.append(_t(272, 164, total_stars or "n/a", size=30, fill=CREAM, weight=700))
    body.append(_t(274, 184, "TOTAL STARS", size=8, fill=GREEN, spacing=1.8))

    skills = (
        ("Problem Solving", "problem_solving_stars"),
        ("C++", "cpp_stars"),
        ("Java", "java_stars"),
        ("Python", "python_stars"),
        ("SQL", "sql_stars"),
    )
    for index, (name, fallback) in enumerate(skills):
        record = _skill(skill_badges, name) or {}
        stars = _integer(record.get("stars"))
        if stars is None:
            stars = _integer(metrics.get(fallback))
        if stars is not None and not 0 <= stars <= 6:
            stars = None
        solved = _display_int(record.get("solved"))
        rank = _display_int(record.get("rank"))
        body += _earned_badge(name, stars, solved, rank, 30 + index * 138, 196)

    return W, H, _doc(W, H, "HackerRank profile figure", "HackerRank challenge totals and five earned skill badges.", body, defs)


def _skill(badges: Dict[str, Any], name: str) -> Optional[Dict[str, Any]]:
    wanted = name.lower()
    for key, value in badges.items():
        if str(key).lower() == wanted and isinstance(value, dict):
            return value
    return None


# ---------------------------------------------------------------------------
# HackerEarth - indigo orbital map
# ---------------------------------------------------------------------------


def prioritize_badges(badges: Any, limit: int = 6) -> Dict[str, Any]:
    """
    Rank verified HackerEarth badges for display.

    - Star tracks keep only the highest earned level per family.
    - Non-track milestones keep the highest one, using the platform's listing
      order (ascending) rather than hardcoded names.
    - Language badges are kept once.
    - No values are invented; only verified names are ranked.
    """
    if not isinstance(badges, list):
        return {"featured": None, "listed": [], "selected": []}

    items: Dict[str, Dict[str, Any]] = {}
    milestone_position = 0
    for raw in badges:
        if not isinstance(raw, str) or not raw.strip():
            continue
        name = raw.strip()
        lowered = name.lower()
        match = re.match(r"^(.+?)\s*-\s*(\d+)\s*stars?$", name, re.IGNORECASE)
        if match:
            family = match.group(1).strip().lower()
            stars = int(match.group(2))
            key = "stars:" + family
            candidate = {"name": name, "family": family.title(), "stars": stars, "score": stars}
        elif "language" in lowered:
            key = "language"
            candidate = {"name": name, "family": "Language", "stars": None, "score": 1}
        else:
            key = "milestone"
            candidate = {"name": name, "family": "Milestone", "stars": None, "score": 100 + milestone_position}
            milestone_position += 1
        existing = items.get(key)
        if existing is None or candidate["score"] > existing["score"]:
            items[key] = candidate

    ordered = sorted(items.values(), key=lambda item: (-item["score"], item["name"].lower()))
    featured = next((item for item in ordered if item["family"] == "Milestone"), None)
    selected = ordered[:limit]
    return {
        "featured": featured,
        "selected": selected,
        "listed": [item for item in selected if item is not featured],
    }


def _render_hackerearth(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, PANEL = "#0E1128", "#151A38"
    BLUE, LIGHT, GOLD = "#5C6BFF", "#9AA6FF", "#E8B04B"
    CREAM, MUTED_HE = "#F5F2EC", "#8890B8"

    defs = """<defs>
  <radialGradient id="he-medal" cx="0.4" cy="0.3" r="0.8">
    <stop offset="0" stop-color="#3B4AA8"/>
    <stop offset="1" stop-color="#141A3A"/>
  </radialGradient>
</defs>"""

    body = [
        _r(0, 0, W, H, BG, rx=18),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=18, stroke="#232A52", stroke_width=1),
        _logo("hackerearth", 36, 26, 26, LIGHT),
        _t(70, 47, "HackerEarth", size=18, fill=CREAM, weight=700),
    ]
    body += _identity(entry, 36, 72)

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "HackerEarth", 36, 200)
        return W, H, _doc(W, H, "HackerEarth profile figure", "HackerEarth statistics unavailable.", body, defs)

    points = _display_int(metrics.get("points"))
    solved = _display_int(metrics.get("solved"))
    submissions = _display_int(metrics.get("submissions"))
    badge_count = _integer(metrics.get("badges_count"))
    badges = metrics.get("badges") if isinstance(metrics.get("badges"), list) else []
    priority = prioritize_badges(badges)
    featured = priority["featured"]

    body.append(_t(40, 160, points or "n/a", size=56, fill=CREAM, weight=700))
    body.append(_t(44, 182, "POINTS", size=8.5, fill=LIGHT, spacing=2.2, weight=700))

    for index, (label, value) in enumerate((
        ("SOLVED", solved),
        ("SUBMISSIONS", submissions),
        ("BADGES", badge_count if badge_count is not None else None),
    )):
        x = 40 + index * 120
        body.append(_t(x, 228, value or "n/a", size=24, fill=CREAM, weight=700))
        body.append(_t(x, 246, label, size=7.2, fill=MUTED_HE, spacing=1.4))

    body.append(_l(310, 120, 310, 388, "#232A52", 1, 0.8))

    medal_x, medal_y = 175.0, 335.0
    body.append(_c(medal_x, medal_y, 66, "none", stroke=GOLD, stroke_width=0.8, opacity=0.45))
    body.append(_c(medal_x, medal_y, 58, "url(#he-medal)", stroke=GOLD, stroke_width=1.4))
    body.append(_c(medal_x, medal_y, 46, "none", stroke=GOLD, stroke_width=0.8, opacity=0.8))
    body.append(_p(
        "M%s 322 Q%s 352 %s 352 Q%s 352 %s 322"
        % (_n(medal_x - 34), _n(medal_x - 18), _n(medal_x), _n(medal_x + 18), _n(medal_x + 34)),
        "none", stroke=GOLD, stroke_width=1, opacity=0.8,
    ))
    if featured:
        body.append(_t(medal_x, medal_y - 2, featured["name"].upper(), size=15, fill=GOLD, anchor="middle", weight=700, spacing=1.6))
        body.append(_t(medal_x, medal_y + 16, "HACKEREARTH MILESTONE", size=5.8, fill=MUTED_HE, anchor="middle", spacing=0.8))
    else:
        body.append(_t(medal_x, medal_y + 4, "NO MILESTONE", size=11, fill=MUTED_HE, anchor="middle", spacing=1.0))

    body.append(_t(330, 132, "ACHIEVEMENTS", size=8, fill=MUTED_HE, spacing=1.8))
    listed = priority["listed"]
    for index, item in enumerate(listed):
        row = 160 + index * 42
        body.append(_l(330, row - 16, 684, row - 16, "#232A52", 1, 0.8))
        body.append(_p(_hexagon_path(342, row - 3, 11), "#1D2448", stroke=GOLD, stroke_width=1))
        if item["stars"]:
            body.append(_t(342, row, str(item["stars"]), size=7.5, fill=GOLD, anchor="middle", weight=700))
        else:
            body.append(_star(342, row - 4, 3.4, GOLD))
        body.append(_t(362, row + 3, item["name"], size=9.5, fill=CREAM))
        suffix = ("%d★" % item["stars"]) if item["stars"] is not None else ""
        if suffix:
            body.append(_t(684, row + 3, suffix, size=9, fill=GOLD, anchor="end", weight=700))

    if not listed:
        body.append(_t(330, 170, "No earned achievements listed", size=10, fill=MUTED_HE))

    body.append(_t(330, 384, "Highest achievement per track · all values from saved profile data", size=7.2, fill=MUTED_HE))

    return W, H, _doc(W, H, "HackerEarth profile figure", "HackerEarth points, solved, submissions, Master milestone and prioritized achievements.", body, defs)


# ---------------------------------------------------------------------------
# GeeksforGeeks - light editorial scorecard
# ---------------------------------------------------------------------------


def _render_geeksforgeeks(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, INK, GREEN = "#F7F7F2", "#16261B", "#2F8D46"
    MUTED_GFG, LINE, SOFT = "#5F7065", "#D8E2DA", "#EAF3EC"

    body = [
        _r(0, 0, W, H, BG, rx=16),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=16, stroke=LINE, stroke_width=1),
        _logo("geeksforgeeks", 36, 26, 26, GREEN),
        _t(70, 47, "GeeksforGeeks", size=18, fill=INK, weight=700),
    ]
    body += _identity(entry, 36, 72)

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "GeeksforGeeks", 36, 200)
        return W, H, _doc(W, H, "GeeksforGeeks profile figure", "GeeksforGeeks statistics unavailable.", body)

    score = _display_int(metrics.get("coding_score"))
    solved = _display_int(metrics.get("solved"))
    basic = _integer(metrics.get("basic_solved"))
    easy = _integer(metrics.get("easy_solved"))
    medium = _integer(metrics.get("medium_solved"))
    hard = _integer(metrics.get("hard_solved"))
    active_days = _display_int(metrics.get("active_days_2026"))
    current = _display_int(metrics.get("current_streak_days"))
    longest = _display_int(metrics.get("longest_streak_days"))
    potd = _display_int(metrics.get("potd_solved"))
    monthly = _display_int(metrics.get("monthly_score"))
    submissions = _display_int(metrics.get("submissions_2026"))

    body.append(_p("M70 268 A110 110 0 0 1 290 268", "none", stroke=LINE, stroke_width=10))
    body.append(_p("M70 268 A110 110 0 0 1 290 268", "none", stroke=GREEN, stroke_width=2))
    for index in range(9):
        angle = math.radians(180 + index * 22.5)
        x1, y1 = 180 + 102 * math.cos(angle), 268 + 102 * math.sin(angle)
        x2, y2 = 180 + 94 * math.cos(angle), 268 + 94 * math.sin(angle)
        body.append(_l(x1, y1, x2, y2, GREEN, 1, 0.5))
    body.append(_t(180, 248, score or "n/a", size=68, fill=INK, anchor="middle", weight=700))
    body.append(_t(180, 272, "CODING SCORE", size=8.5, fill=GREEN, anchor="middle", spacing=2.0))
    body.append(_t(180, 294, ("%s problems solved" % solved) if solved else "problems n/a", size=9.5, fill=MUTED_GFG, anchor="middle"))

    columns = (("BASIC", basic, "#9DBFA6"), ("EASY", easy, "#7CB98A"), ("MEDIUM", medium, GREEN), ("HARD", hard, "#1F6B33"))
    valid = [value for _, value, _ in columns if value is not None]
    maximum = max(valid) if valid else 0
    base_y = 282.0
    body.append(_t(392, 138, "DIFFICULTY DISTRIBUTION", size=7.5, fill=MUTED_GFG, spacing=1.6))
    for index, (label, value, color) in enumerate(columns):
        x = 400 + index * 74
        body.append(_r(x, 150, 42, 132, SOFT, rx=3, stroke=LINE, stroke_width=1))
        if value is not None and maximum > 0:
            height = 132 * value / maximum
            body.append(_r(x, base_y - height, 42, height, color, rx=3))
        body.append(_t(x + 21, base_y + 16, label, size=7, fill=MUTED_GFG, anchor="middle", spacing=0.8))
        body.append(_t(x + 21, base_y + 32, "{:,}".format(value) if value is not None else "n/a", size=10, fill=INK, anchor="middle"))

    body.append(_l(36, 330, 684, 330, LINE, 1))
    stats = (
        ("ACTIVE DAYS", active_days),
        ("CURRENT STREAK", current),
        ("LONGEST STREAK", longest),
        ("POTD SOLVED", potd),
        ("MONTHLY SCORE", monthly),
        ("2026 SUBMISSIONS", submissions),
    )
    for index, (label, value) in enumerate(stats):
        x = 36 + index * 112
        body.append(_t(x, 352, label, size=6.8, fill=MUTED_GFG, spacing=0.8))
        body.append(_t(x, 372, value or "n/a", size=14, fill=INK, weight=700))

    return W, H, _doc(W, H, "GeeksforGeeks profile figure", "GeeksforGeeks coding score, difficulty distribution and practice activity.", body)


# ---------------------------------------------------------------------------
# Topic & Skill Mastery - tiered proportional ledger
# ---------------------------------------------------------------------------


def _normalize_topics(metrics: Dict[str, Any]) -> Dict[str, List[Dict[str, Any]]]:
    raw = metrics.get("topic_problem_counts")
    result: Dict[str, List[Dict[str, Any]]] = {tier: [] for tier in TIER_ORDER}
    if not isinstance(raw, dict):
        return result

    for tier in TIER_ORDER:
        entries = raw.get(tier)
        if not isinstance(entries, list):
            continue
        by_name: Dict[str, Dict[str, Any]] = {}
        for item in entries:
            if not isinstance(item, dict):
                continue
            name = item.get("tagName")
            count = item.get("problemsSolved")
            if not isinstance(name, str) or not name.strip():
                continue
            parsed = _integer(count, minimum=0)
            if parsed is None:
                continue
            key = name.strip().lower()
            candidate = {"name": name.strip(), "count": parsed}
            if key not in by_name or parsed > by_name[key]["count"]:
                by_name[key] = candidate
        result[tier] = sorted(by_name.values(), key=lambda item: (-item["count"], item["name"].lower()))
    return result


def proportional_width(count: int, maximum: int, available: float) -> float:
    """Width for a count, normalized against the global maximum."""
    if maximum <= 0 or available <= 0:
        return 0.0
    return max(0.0, min(float(available), float(available) * count / maximum))


def tier_summary(topics: Dict[str, List[Dict[str, Any]]]) -> Dict[str, Dict[str, Any]]:
    summary = {}
    for tier in TIER_ORDER:
        entries = topics.get(tier, [])
        summary[tier] = {
            "total": sum(entry["count"] for entry in entries),
            "topics": len(entries),
            "top": entries[0] if entries else None,
        }
    return summary


def top_topics(topics: Dict[str, List[Dict[str, Any]]], limit: int = 3) -> List[Dict[str, Any]]:
    by_name: Dict[str, Dict[str, Any]] = {}
    for tier in TIER_ORDER:
        for entry in topics.get(tier, []):
            key = entry["name"].lower()
            candidate = {"name": entry["name"], "count": entry["count"], "tier": tier}
            if key not in by_name or candidate["count"] > by_name[key]["count"]:
                by_name[key] = candidate
    ranked = sorted(by_name.values(), key=lambda item: (-item["count"], item["name"].lower()))
    return ranked[:limit]


def _ring_arc_path(
    cx: float,
    cy: float,
    r_out: float,
    r_in: float,
    start_deg: float,
    end_deg: float,
) -> str:
    a0 = math.radians(start_deg)
    a1 = math.radians(end_deg)
    x1_out = cx + r_out * math.cos(a0)
    y1_out = cy + r_out * math.sin(a0)
    x2_out = cx + r_out * math.cos(a1)
    y2_out = cy + r_out * math.sin(a1)
    x2_in = cx + r_in * math.cos(a1)
    y2_in = cy + r_in * math.sin(a1)
    x1_in = cx + r_in * math.cos(a0)
    y1_in = cy + r_in * math.sin(a0)
    large = 1 if (end_deg - start_deg) > 180.0 else 0
    return (
        "M%.2f %.2fA%s %s 0 %d 1 %.2f %.2fL%.2f %.2fA%s %s 0 %d 0 %.2f %.2fZ"
        % (
            x1_out, y1_out, _n(r_out), _n(r_out), large, x2_out, y2_out,
            x2_in, y2_in, _n(r_in), _n(r_in), large, x1_in, y1_in,
        )
    )


def _wrap_topic_name(name: str) -> List[str]:
    if len(name) <= 16 or " " not in name:
        return [name]
    mid = len(name) / 2.0
    spaces = [idx for idx, ch in enumerate(name) if ch == " "]
    split_idx = min(spaces, key=lambda idx: abs(idx - mid))
    left = name[:split_idx].strip()
    right = name[split_idx + 1:].strip()
    if not left or not right:
        return [name]
    return [left, right]


def _render_mastery(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 1120, 660
    BG = "#0B0908"
    ORANGE, CREAM, MUTED_M = "#FFA116", "#F5F2EC", "#8A7A63"
    TIER_SHORT = {"advanced": "adv", "intermediate": "int", "fundamental": "fun"}
    RING_RADII = {
        "advanced": (206.0, 180.0),
        "intermediate": (168.0, 142.0),
        "fundamental": (130.0, 104.0),
    }
    CX, CY = 610.0, 350.0

    topics = _normalize_topics(_metrics(entry))
    all_entries = [(tier, topic) for tier in TIER_ORDER for topic in topics.get(tier, [])]
    total = sum(topic["count"] for _, topic in all_entries)

    if total <= 0:
        body = [
            _r(0, 0, W, H, BG, rx=20),
            _r(0.5, 0.5, W - 1, H - 1, "none", rx=20, stroke="#2A2118", stroke_width=1),
            _logo("leetcode", 40, 34, 24, ORANGE),
            _t(70, 54, "Topic & Skill Mastery", size=24, fill=CREAM, weight=700),
        ]
        body += _identity(entry, 40, 80)
        body.append(_t(40, 300, "Topic data unavailable", size=28, fill=MUTED_M))
        body.append(_t(40, 328, "This run returned no tag problem counts.", size=11, fill=MUTED_M))
        body.append(_t(40, 350, "No stale or fabricated topics are shown.", size=11, fill=MUTED_M))
        return W, H, _doc(W, H, "Topic and skill mastery", "LeetCode topic data unavailable.", body)

    summary = tier_summary(topics)
    style = (
        "<style>\n"
        ".seg path{transition:opacity .18s ease, transform .18s ease;transform-origin:610px 350px;cursor:pointer}\n"
        ".lbl{opacity:0;transition:opacity .15s ease;pointer-events:none}\n"
        ".rings:hover .seg path{opacity:.22}\n"
        ".rings .seg:hover path{opacity:1;transform:scale(1.025)}\n"
        ".rings .seg:hover .lbl{opacity:1}\n"
        ".rings:hover .def{opacity:0}\n"
        ".def{transition:opacity .15s ease;pointer-events:none}\n"
        "svg:has(.card-adv:hover) .seg:not(.adv) path,"
        "svg:has(.card-int:hover) .seg:not(.int) path,"
        "svg:has(.card-fun:hover) .seg:not(.fun) path{opacity:.18}\n"
        "svg:has(.card-adv:hover) .def, svg:has(.card-int:hover) .def, svg:has(.card-fun:hover) .def{opacity:0}\n"
        "svg:has(.card-adv:hover) .tl-adv, svg:has(.card-int:hover) .tl-int, svg:has(.card-fun:hover) .tl-fun{opacity:1}\n"
        ".card{cursor:default}\n"
        ".card rect.bgc{transition:fill .15s ease, stroke .15s ease}\n"
        ".card:hover rect.bgc{fill:#1A1510}\n"
        ".card-adv:hover rect.bgc{stroke:#4ADE80} .card-int:hover rect.bgc{stroke:#8B7BFF} .card-fun:hover rect.bgc{stroke:#FFA116}\n"
        ".top:hover .bar{filter:brightness(1.25)}\n"
        "</style>"
    )
    defs = (
        style
        + "\n<defs>\n"
        '<radialGradient id="glow" cx=".5" cy=".5" r=".5"><stop offset="0" stop-color="#FFA116" stop-opacity=".10"/><stop offset="1" stop-color="#FFA116" stop-opacity="0"/></radialGradient>\n'
        '<radialGradient id="core" cx=".5" cy=".42" r=".6"><stop offset="0" stop-color="#1C1610"/><stop offset="1" stop-color="#100D0A"/></radialGradient>\n'
        "</defs>"
    )

    body = [
        _r(0, 0, W, H, BG, rx=20),
        _c(CX, CY, 300, "url(#glow)"),
        _r(0.5, 0.5, W - 1, H - 1, "none", rx=20, stroke="#2A2118", stroke_width=1),
        _logo("leetcode", 40, 34, 24, ORANGE),
        _t(70, 54, "Topic & Skill Mastery", size=24, fill=CREAM, weight=700),
    ]
    body += _identity(entry, 40, 80)
    body.append(_t(1080, 56, "HOVER A RING SEGMENT FOR EXACT COUNTS", size=9, fill=MUTED_M, anchor="end", spacing=1.2))
    body.append(_t(1080, 72, "counts are topic associations, not unique problems", size=8, fill="#5E5244", anchor="end"))
    body.append(_l(40, 100, 1080, 100, "#2A2118", 1))

    for idx, tier in enumerate(TIER_ORDER):
        short = TIER_SHORT[tier]
        color = TIER_COLORS[tier]
        info = summary[tier]
        entries = topics.get(tier, [])
        card_y = 128 + idx * 152
        tier_total = info["total"]
        tier_pct = 100.0 * tier_total / total if total else 0.0
        body.append('<g class="card card-%s"><rect class="bgc" x="40" y="%d" width="300" height="140" rx="14" fill="#14100C" stroke="#2A2118"/>' % (short, card_y))
        body.append(_t(60, card_y + 28, tier.upper(), size=10, fill=color, weight=700, spacing=2))
        body.append(_t(320, card_y + 28, "%.1f%% of total" % tier_pct, size=9, fill=MUTED_M, anchor="end"))
        body.append(
            '<text x="60" y="%d" font-size="32" font-weight="800" fill="%s">%s'
            '<tspan font-size="10" font-weight="500" fill="#A8998A" dx="8">skill points · %d topics</tspan></text>'
            % (card_y + 66, CREAM, "{:,}".format(tier_total), info["topics"])
        )
        if info["top"]:
            top_name = escape(_truncate(info["top"]["name"], 22))
            top_count = "{:,}".format(info["top"]["count"])
            body.append(
                '<text x="60" y="%d" font-size="9.5" fill="%s">Top skill '
                '<tspan fill="#E9E1D6" font-weight="600" dx="4">%s</tspan>'
                '<tspan fill="%s" font-weight="700" dx="6">%s</tspan></text>'
                % (card_y + 90, MUTED_M, top_name, color, top_count)
            )
        else:
            body.append(_t(60, card_y + 90, "No topics recorded", size=9.5, fill=MUTED_M))

        nonzero = [t for t in entries if t["count"] > 0]
        if nonzero and tier_total > 0:
            n_bars = len(nonzero)
            usable = max(10.0, 260.0 - max(0, n_bars - 1) * 1.0)
            raw_widths = [max(0.60, usable * t["count"] / tier_total) for t in nonzero]
            scale = usable / sum(raw_widths) if sum(raw_widths) > usable else 1.0
            cursor = 60.0
            for bar_idx, topic in enumerate(nonzero):
                w = raw_widths[bar_idx] * scale
                op = 1.0 - (0.52 * bar_idx / max(1, n_bars - 1)) if n_bars > 1 else 1.0
                body.append(
                    '<rect x="%.2f" y="%d" width="%.2f" height="8" rx="1.5" fill="%s" opacity="%.2f"><title>%s: %s</title></rect>'
                    % (cursor, card_y + 106, w, color, op, escape(topic["name"]), "{:,}".format(topic["count"]))
                )
                cursor += w + 1.0
        body.append(_t(60, card_y + 128, "topic split · hover card to isolate ring", size=7.5, fill="#5E5244", spacing=0.4))
        body.append("</g>")

    body.append('<g class="rings">')
    body.append('<circle cx="610" cy="350" r="94" fill="url(#core)" stroke="#2A2118" pointer-events="none"/>')
    for tier in TIER_ORDER:
        r_out, r_in = RING_RADII[tier]
        r_mid = (r_out + r_in) / 2.0
        body.append('<circle cx="610" cy="350" r="%.1f" fill="none" stroke="#17120D" stroke-width="26"/>' % r_mid)

    for tier in TIER_ORDER:
        short = TIER_SHORT[tier]
        r_out, r_in = RING_RADII[tier]
        entries = [t for t in topics.get(tier, []) if t["count"] > 0]
        tier_total = sum(t["count"] for t in entries)
        if not entries or tier_total <= 0:
            continue
        n_seg = len(entries)
        gap_deg = min(0.9, 120.0 / n_seg)
        avail_deg = 360.0 - n_seg * gap_deg
        cursor_deg = -90.0
        for seg_idx, topic in enumerate(entries):
            sweep_deg = avail_deg * topic["count"] / tier_total
            start_deg = cursor_deg + gap_deg / 2.0
            end_deg = start_deg + sweep_deg
            cursor_deg += gap_deg + sweep_deg
            fill = TIER_COLORS[tier] if seg_idx % 2 == 0 else TIER_ALT_COLORS[tier]
            path_d = _ring_arc_path(CX, CY, r_out, r_in, start_deg, end_deg)
            rank_num = seg_idx + 1
            tier_pct = 100.0 * topic["count"] / tier_total
            title_txt = "%s · %s: %s pts (#%d of %d)" % (
                tier.title(), topic["name"], "{:,}".format(topic["count"]), rank_num, n_seg,
            )
            body.append('<g class="seg %s"><path d="%s" fill="%s"><title>%s</title></path>' % (
                short, path_d, fill, escape(title_txt),
            ))
            lines = _wrap_topic_name(topic["name"])
            body.append('<g class="lbl" text-anchor="middle">')
            if len(lines) == 2:
                body.append('<text x="610" y="312" font-size="9" font-weight="700" fill="%s" letter-spacing="2">%s</text>' % (TIER_COLORS[tier], tier.upper()))
                body.append('<text x="610" y="338" font-size="17" font-weight="700" fill="%s">%s</text>' % (CREAM, escape(lines[0])))
                body.append('<text x="610" y="358" font-size="17" font-weight="700" fill="%s">%s</text>' % (CREAM, escape(lines[1])))
                body.append('<text x="610" y="390" font-size="22" font-weight="800" fill="%s">%s<tspan font-size="10" font-weight="500" fill="#A8998A" dx="4">pts</tspan></text>' % (TIER_COLORS[tier], "{:,}".format(topic["count"])))
                body.append('<text x="610" y="408" font-size="8.5" fill="%s">#%d of %d · %.1f%% of tier</text>' % (MUTED_M, rank_num, n_seg, tier_pct))
            else:
                body.append('<text x="610" y="321" font-size="9" font-weight="700" fill="%s" letter-spacing="2">%s</text>' % (TIER_COLORS[tier], tier.upper()))
                body.append('<text x="610" y="347" font-size="17" font-weight="700" fill="%s">%s</text>' % (CREAM, escape(lines[0])))
                body.append('<text x="610" y="379" font-size="22" font-weight="800" fill="%s">%s<tspan font-size="10" font-weight="500" fill="#A8998A" dx="4">pts</tspan></text>' % (TIER_COLORS[tier], "{:,}".format(topic["count"])))
                body.append('<text x="610" y="397" font-size="8.5" fill="%s">#%d of %d · %.1f%% of tier</text>' % (MUTED_M, rank_num, n_seg, tier_pct))
            body.append("</g></g>")

    body.append(
        '<g class="def" text-anchor="middle">'
        '<text x="610" y="354" font-size="38" font-weight="800" fill="%s">%s</text>'
        '<text x="610" y="374" font-size="9" fill="%s" letter-spacing="1.8">TOTAL SKILL POINTS</text>'
        "</g>" % (CREAM, "{:,}".format(total), ORANGE)
    )
    for tier in TIER_ORDER:
        short = TIER_SHORT[tier]
        info = summary[tier]
        tier_pct = 100.0 * info["total"] / total if total else 0.0
        body.append(
            '<g class="lbl tl-%s" text-anchor="middle">'
            '<text x="610" y="334" font-size="9" font-weight="700" fill="%s" letter-spacing="2">%s</text>'
            '<text x="610" y="368" font-size="34" font-weight="800" fill="%s">%s</text>'
            '<text x="610" y="386" font-size="8.5" fill="%s">%d topics · %.1f%% of total</text>'
            "</g>" % (short, TIER_COLORS[tier], tier.upper(), CREAM, "{:,}".format(info["total"]), MUTED_M, info["topics"], tier_pct)
        )
    body.append("</g>")

    for lx, tier in ((460, "advanced"), (570, "intermediate"), (680, "fundamental")):
        body.append(_c(lx, 600, 5, TIER_COLORS[tier]))
        body.append(_t(lx + 12, 603.5, tier.title(), size=10, fill="#A8998A"))

    ranked = top_topics(topics)
    max_ranked = ranked[0]["count"] if ranked else 1
    medals = ("#FFD36A", "#C9CED6", "#E8A36A")
    body.append(_t(860, 150, "TOP 3 SKILLS", size=10, fill=MUTED_M, weight=700, spacing=2))
    for idx, item in enumerate(ranked):
        ry = 166 + idx * 74
        color = TIER_COLORS[item["tier"]]
        medal = medals[idx]
        bar_w = 186.0 * item["count"] / max_ranked if max_ranked else 0.0
        body.append(
            '<g class="top"><title>%s: %s pts (%s)</title><rect x="852" y="%d" width="236" height="60" fill="transparent"/>'
            % (escape(item["name"]), "{:,}".format(item["count"]), item["tier"].title(), ry)
        )
        body.append(
            '<circle cx="872" cy="%d" r="12" fill="%s" fill-opacity=".16" stroke="%s" stroke-opacity=".6"/>'
            '<text x="872" y="%d" font-size="10" font-weight="800" fill="%s" text-anchor="middle">%d</text>'
            % (ry + 20, medal, medal, ry + 23.5, medal, idx + 1)
        )
        body.append(_t(894, ry + 24, _truncate(item["name"], 18), size=14, fill=CREAM, weight=700))
        body.append(_t(1080, ry + 24, "{:,}".format(item["count"]), size=14, fill=color, weight=800, anchor="end"))
        body.append(_t(894, ry + 38, item["tier"].upper(), size=8, fill=MUTED_M, spacing=1))
        body.append(_r(894, ry + 45, 186, 5, "#211A12", rx=2.5))
        body.append('<rect class="bar" x="894" y="%d" width="%.1f" height="5" rx="2.5" fill="%s"/>' % (ry + 45, bar_w, color))
        body.append("</g>")

    total_topics = sum(summary[t]["topics"] for t in TIER_ORDER)
    fun_pct = 100.0 * summary["fundamental"]["total"] / total if total else 0.0
    top1_pct = 100.0 * ranked[0]["count"] / total if ranked and total else 0.0
    top1_name = _truncate(ranked[0]["name"], 15) if ranked else "Top skill"

    body.append(_l(860, 420, 1080, 420, "#2A2118", 1))
    body.append(_t(860, 452, str(total_topics), size=18, fill=CREAM, weight=800))
    body.append(_t(940, 451, "topics practised", size=9.5, fill="#A8998A"))
    body.append(_t(860, 486, "%.0f%%" % fun_pct, size=18, fill=CREAM, weight=800))
    body.append(_t(940, 485, "from Fundamental", size=9.5, fill="#A8998A"))
    body.append(_t(860, 520, "%.1f%%" % top1_pct, size=18, fill=CREAM, weight=800))
    body.append(_t(940, 519, "%s share of all" % top1_name, size=9.5, fill="#A8998A"))

    desc = (
        "Three-ring chart of %s LeetCode topic-tagged solves: Advanced %s across %d topics, "
        "Intermediate %s across %d topics, Fundamental %s across %d topics. Hover a segment to see its exact count."
        % (
            "{:,}".format(total),
            "{:,}".format(summary["advanced"]["total"]), summary["advanced"]["topics"],
            "{:,}".format(summary["intermediate"]["total"]), summary["intermediate"]["topics"],
            "{:,}".format(summary["fundamental"]["total"]), summary["fundamental"]["topics"],
        )
    )
    return W, H, _doc(W, H, "Topic and skill mastery", desc, body, defs)


# ---------------------------------------------------------------------------
# Registry, validation and writing
# ---------------------------------------------------------------------------


PLATFORM_RENDERERS: Dict[str, Callable[[Optional[Dict[str, Any]]], Tuple[int, int, str]]] = {
    "leetcode": _render_leetcode,
    "codeforces": _render_codeforces,
    "codechef": _render_codechef,
    "hackerrank": _render_hackerrank,
    "hackerearth": _render_hackerearth,
    "geeksforgeeks": _render_geeksforgeeks,
}

MASTERY_FILENAME = "topic-skill-mastery.svg"


def generate_all_visuals(data: Sequence[Any]) -> Dict[str, str]:
    """Generate all seven SVG documents from external-statistics entries."""
    if not isinstance(data, (list, tuple)):
        raise VisualError("External statistics data must be a list")

    visuals: Dict[str, str] = {}
    for name, renderer in PLATFORM_RENDERERS.items():
        _, _, svg = renderer(_entry(data, name))
        visuals["platforms/%s.svg" % name] = svg
    _, _, mastery = _render_mastery(_entry(data, "leetcode"))
    visuals[MASTERY_FILENAME] = mastery
    return visuals


def validate_visual_svg(svg_text: str) -> bool:
    """Validate structure, self-containment and safety of one visual SVG."""
    if not isinstance(svg_text, str) or not svg_text.strip():
        raise VisualValidationError("SVG output is empty")
    try:
        root = ElementTree.fromstring(svg_text)
    except ElementTree.ParseError as error:
        raise VisualValidationError("SVG is not well-formed XML: %s" % error) from None

    if root.tag != "{%s}svg" % SVG_NS:
        raise VisualValidationError("SVG root element or namespace is missing")
    if not root.attrib.get("viewBox"):
        raise VisualValidationError("SVG viewBox is missing")

    for element in root.iter():
        tag = element.tag.rsplit("}", 1)[-1]
        if tag in ("script", "foreignObject", "image"):
            raise VisualValidationError("SVG contains unsupported element: %s" % tag)
        for attribute, value in element.attrib.items():
            local = attribute.rsplit("}", 1)[-1]
            if local.lower().startswith("on"):
                raise VisualValidationError("SVG contains an event handler attribute")
            if local == "href" and tag != "a" and (
                value.startswith("http") or value.startswith("//")
            ):
                raise VisualValidationError("SVG contains an external resource reference")
        if tag == "style" and "url(http" in (element.text or ""):
            raise VisualValidationError("SVG style references an external resource")
    return True


def write_visuals(input_path: Path, output_dir: Path) -> List[Path]:
    """Generate, validate and atomically write all seven assets."""
    input_path = Path(input_path)
    output_dir = Path(output_dir)

    try:
        data = json.loads(input_path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as error:
        raise VisualError(
            "Cannot read external statistics JSON: %s" % type(error).__name__
        ) from None

    visuals = generate_all_visuals(data)
    for relative, svg in visuals.items():
        try:
            validate_visual_svg(svg)
        except VisualValidationError as error:
            raise VisualError("%s failed validation: %s" % (relative, error)) from None

    written: List[Path] = []
    for relative in sorted(visuals):
        target = output_dir / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        descriptor, temporary = tempfile.mkstemp(prefix=".visual-", suffix=".svg", dir=str(target.parent))
        try:
            with os.fdopen(descriptor, "w", encoding="utf-8") as handle:
                handle.write(visuals[relative])
                handle.flush()
                os.fsync(handle.fileno())
            os.replace(temporary, target)
            os.chmod(target, 0o644)
        except Exception:
            try:
                os.unlink(temporary)
            except OSError:
                pass
            raise
        written.append(target)
    return written


def validate_visual_directory(output_dir: Path) -> List[Path]:
    """Validate the seven expected assets in an output directory."""
    output_dir = Path(output_dir)
    expected = ["platforms/%s.svg" % name for name in PLATFORM_RENDERERS]
    expected.append(MASTERY_FILENAME)

    validated = []
    for relative in expected:
        path = output_dir / relative
        if not path.is_file():
            raise VisualValidationError("Missing generated asset: %s" % relative)
        validate_visual_svg(path.read_text(encoding="utf-8"))
        validated.append(path)
    return validated


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="python3 -m scripts.external_stats.profile_visuals",
        description=(
            "Generate the platform-native figures and topic mastery ledger from "
            "the external statistics JSON contract."
        ),
    )
    parser.add_argument("--input", type=Path, default=Path("docs/generated/external-stats.json"))
    parser.add_argument("--output-dir", type=Path, default=Path("docs/generated"))
    parser.add_argument(
        "--validate", action="store_true",
        help="Validate the seven expected assets under --output-dir and exit.",
    )
    return parser


def main(argv=None) -> int:
    args = build_parser().parse_args(argv)
    try:
        if args.validate:
            for path in validate_visual_directory(args.output_dir):
                print("SVG valid: %s" % path)
            return 0
        written = write_visuals(args.input, args.output_dir)
    except (VisualError, OSError) as error:
        print("Error: %s" % error, file=sys.stderr)
        return 1
    for path in written:
        print("Generated: %s" % path)
    return 0


if __name__ == "__main__":
    sys.exit(main())
