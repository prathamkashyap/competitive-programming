"""
Premium black visual system for competitive programming profiles.

Generates six independent platform figures and a separate circular topic
mastery chart from the generated external-statistics JSON contract. It never
retrieves platform data, never reads screenshots, and never combines solved
counts across platforms.

Usage:
    python3 -m scripts.external_stats.profile_visuals \
        --input docs/generated/external-stats.json \
        --output-dir docs/generated
"""

import argparse
import json
import math
import os
import sys
import tempfile
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Callable, Dict, List, Optional, Sequence, Tuple
from xml.etree import ElementTree
from xml.sax.saxutils import escape, quoteattr

SVG_NS = "http://www.w3.org/2000/svg"

WIDTH = 720
HEIGHT = 440
MASTERY_WIDTH = 900
MASTERY_HEIGHT = 960

DISPLAY_FONT = "Georgia, 'Times New Roman', serif"
SANS_FONT = "'Segoe UI', 'Helvetica Neue', Arial, sans-serif"
MONO_FONT = "ui-monospace, 'SFMono-Regular', Menlo, Consolas, monospace"

BG = "#080809"
CARD = "#111113"
RAISED = "#19191C"
BORDER = "#303035"
TEXT = "#F5F2EC"
SECONDARY = "#A4A1A0"
MUTED = "#69696F"
GOLD = "#D6B36A"
GOLD_LIGHT = "#F0D9A2"
GOLD_DEEP = "#8A6F3D"
AMBER = "#C99A4B"
VIOLET = "#8E7CC3"
EMERALD = "#5FA88A"
CORAL = "#C97B6B"
SLATE = "#7C8B99"

TIER_COLORS = {
    "fundamental": AMBER,
    "intermediate": VIOLET,
    "advanced": EMERALD,
}
TIER_ORDER = ("advanced", "intermediate", "fundamental")

_UNAVAILABLE_STATUSES = {"failed", "unavailable", "unconfigured"}


class VisualError(Exception):
    """Raised when visual generation cannot complete safely."""


class VisualValidationError(VisualError):
    """Raised when a generated SVG fails validation."""


# ---------------------------------------------------------------------------
# Primitives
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
    fill: str = TEXT,
    weight: Optional[int] = None,
    anchor: Optional[str] = None,
    family: Optional[str] = None,
    spacing: Optional[float] = None,
    opacity: Optional[float] = None,
) -> str:
    attributes = _attrs(
        x=x,
        y=y,
        font_size=size,
        fill=fill,
        font_weight=weight,
        text_anchor=anchor,
        font_family=family,
        letter_spacing=spacing,
        opacity=opacity,
    )
    return "<text %s>%s</text>" % (attributes, escape(str(value)))


def _link(
    x: float,
    y: float,
    href: str,
    value: str,
    size: float = 10,
    fill: str = SECONDARY,
    anchor: Optional[str] = None,
    family: Optional[str] = None,
) -> str:
    attributes = _attrs(
        x=x,
        y=y,
        font_size=size,
        fill=fill,
        text_anchor=anchor,
        font_family=family,
    )
    return '<text %s><a href=%s>%s</a></text>' % (
        attributes,
        quoteattr(href),
        escape(value),
    )


def _r(
    x: float,
    y: float,
    width: float,
    height: float,
    fill: str,
    rx: Optional[float] = None,
    stroke: Optional[str] = None,
    stroke_width: Optional[float] = None,
    opacity: Optional[float] = None,
) -> str:
    return "<rect %s/>" % _attrs(
        x=x,
        y=y,
        width=max(0.0, width),
        height=max(0.0, height),
        fill=fill,
        rx=rx,
        stroke=stroke,
        stroke_width=stroke_width,
        opacity=opacity,
    )


def _c(
    cx: float,
    cy: float,
    radius: float,
    fill: str,
    opacity: Optional[float] = None,
    stroke: Optional[str] = None,
    stroke_width: Optional[float] = None,
) -> str:
    return "<circle %s/>" % _attrs(
        cx=cx,
        cy=cy,
        r=max(0.0, radius),
        fill=fill,
        opacity=opacity,
        stroke=stroke,
        stroke_width=stroke_width,
    )


def _l(
    x1: float,
    y1: float,
    x2: float,
    y2: float,
    stroke: str = BORDER,
    stroke_width: float = 1,
    opacity: Optional[float] = None,
) -> str:
    return "<line %s/>" % _attrs(
        x1=x1,
        y1=y1,
        x2=x2,
        y2=y2,
        stroke=stroke,
        stroke_width=stroke_width,
        opacity=opacity,
    )


def _p(
    d: str,
    fill: str,
    stroke: Optional[str] = None,
    stroke_width: Optional[float] = None,
    opacity: Optional[float] = None,
    title: Optional[str] = None,
) -> str:
    inner = "<title>%s</title>" % escape(title) if title else ""
    return "<path %s>%s</path>" % (
        _attrs(
            d=d,
            fill=fill,
            stroke=stroke,
            stroke_width=stroke_width,
            opacity=opacity,
        ),
        inner,
    )


def _diamond(cx: float, cy: float, size: float, fill: str, stroke: Optional[str] = None) -> str:
    d = "M%s,%s L%s,%s L%s,%s L%s,%s Z" % (
        _n(cx),
        _n(cy - size),
        _n(cx + size),
        _n(cy),
        _n(cx),
        _n(cy + size),
        _n(cx - size),
        _n(cy),
    )
    return _p(d, fill, stroke=stroke, stroke_width=1 if stroke else None)


def _star(cx: float, cy: float, size: float = 5, fill: str = GOLD) -> str:
    points = []
    for index in range(10):
        radius = size if index % 2 == 0 else size * 0.42
        angle = math.radians(-90 + index * 36)
        points.append(
            "%s,%s"
            % (
                _n(cx + radius * math.cos(angle)),
                _n(cy + radius * math.sin(angle)),
            )
        )
    return _p("M%s Z" % " L".join(points), fill)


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
    value: Any,
    minimum: Optional[float] = None,
    maximum: Optional[float] = None,
    decimals: Optional[int] = None,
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


def _format_timestamp(value: Any) -> Optional[str]:
    if not isinstance(value, str) or not value.strip():
        return None
    text = value.strip()
    try:
        moment = datetime.fromisoformat(text.replace("Z", "+00:00"))
    except ValueError:
        return None
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    moment = moment.astimezone(timezone.utc)
    if "T" not in text:
        return moment.strftime("%Y-%m-%d")
    return moment.strftime("%Y-%m-%d %H:%M UTC")


def _status(entry: Optional[Dict[str, Any]]) -> Tuple[str, str]:
    value = str((entry or {}).get("status") or "unavailable").lower()
    label = value.upper()
    color = {
        "success": GOLD,
        "partial": AMBER,
        "failed": CORAL,
        "unconfigured": MUTED,
        "unavailable": MUTED,
    }.get(value, MUTED)
    return label, color


def _source(entry: Optional[Dict[str, Any]]) -> Tuple[str, str, bool]:
    value = str((entry or {}).get("source_type") or "").lower()
    if value == "live":
        return "LIVE", GOLD_LIGHT, False
    if value in ("screenshot_snapshot", "snapshot"):
        return "SNAPSHOT", SLATE, True
    return "SOURCE UNKNOWN", MUTED, False


# ---------------------------------------------------------------------------
# Shared frame, header and footer
# ---------------------------------------------------------------------------


def _defs(prefix: str) -> str:
    return """<defs>
  <radialGradient id="%(p)s-glow" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="%(gold)s" stop-opacity="0.16"/>
    <stop offset="1" stop-color="%(gold)s" stop-opacity="0"/>
  </radialGradient>
  <radialGradient id="%(p)s-cool" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="%(violet)s" stop-opacity="0.10"/>
    <stop offset="1" stop-color="%(violet)s" stop-opacity="0"/>
  </radialGradient>
  <linearGradient id="%(p)s-metal" x1="0" y1="0" x2="1" y2="1">
    <stop offset="0" stop-color="%(light)s"/>
    <stop offset="0.45" stop-color="%(gold)s"/>
    <stop offset="1" stop-color="%(deep)s"/>
  </linearGradient>
  <linearGradient id="%(p)s-panel" x1="0" y1="0" x2="0" y2="1">
    <stop offset="0" stop-color="#19191C"/>
    <stop offset="1" stop-color="#0C0C0E"/>
  </linearGradient>
  <pattern id="%(p)s-grain" width="18" height="18" patternUnits="userSpaceOnUse">
    <circle cx="1" cy="1" r="0.7" fill="#303035" opacity="0.5"/>
  </pattern>
</defs>""" % {
        "p": prefix,
        "gold": GOLD,
        "light": GOLD_LIGHT,
        "deep": GOLD_DEEP,
        "violet": VIOLET,
    }


def _frame(prefix: str, width: int = WIDTH, height: int = HEIGHT, glow: Tuple[float, float] = (590, 70)) -> List[str]:
    return [
        _r(0, 0, width, height, BG, rx=20),
        _r(0, 0, width, height, "url(#%s-grain)" % prefix, rx=20, opacity=0.35),
        _c(glow[0], glow[1], 230, "url(#%s-glow)" % prefix),
        _c(width * 0.15, height * 0.9, 190, "url(#%s-cool)" % prefix),
        _r(0.5, 0.5, width - 1, height - 1, "none", rx=20, stroke=BORDER, stroke_width=1),
        _l(40, 38, 64, 38, GOLD, 1, 0.9),
        _diamond(72, 38, 2.4, GOLD),
    ]


def _header(
    entry: Optional[Dict[str, Any]],
    platform_name: str,
    width: int = WIDTH,
) -> List[str]:
    left = 40
    right = width - 40
    status_label, status_color = _status(entry)
    source_label, source_color, is_snapshot = _source(entry)
    timestamp = _format_timestamp((entry or {}).get("retrieved_at"))
    timestamp_text = (
        ("verified %s" % timestamp)
        if timestamp and is_snapshot
        else (timestamp or "timestamp unavailable")
    )

    lines = [
        _t(left, 48, platform_name.upper(), size=12, weight=700, spacing=3.4),
        _line_header_identity(entry, left),
        _t(right, 44, status_label, size=8.5, fill=status_color, anchor="end", spacing=1.6, weight=700),
        _t(right, 60, source_label, size=8.5, fill=source_color, anchor="end", spacing=1.6, weight=700),
        _t(
            right,
            76,
            timestamp_text,
            size=8.5,
            fill=MUTED,
            anchor="end",
            family=MONO_FONT,
        ),
        _l(left, 88, right, 88, BORDER, 1, 0.9),
    ]
    return lines


def _line_header_identity(entry: Optional[Dict[str, Any]], left: float) -> str:
    username = (entry or {}).get("username")
    profile_url = (entry or {}).get("profile_url")
    handle = "@%s" % username if username else "handle unavailable"
    if isinstance(profile_url, str) and profile_url:
        display = profile_url.split("://", 1)[-1].rstrip("/")
        return _link(left, 66, profile_url, "%s · %s" % (handle, display), size=9.5)
    return _t(left, 66, handle, size=9.5, fill=SECONDARY)


def _footer(width: int = WIDTH, height: int = HEIGHT) -> List[str]:
    return [
        _l(40, height - 34, width - 40, height - 34, BORDER, 1, 0.6),
        _t(40, height - 16, "prathamkashyap / competitive-programming", size=7.5, fill=MUTED, family=MONO_FONT),
        _t(width - 40, height - 16, "independent platform figures · counts never combined", size=7.5, fill=MUTED, anchor="end", family=MONO_FONT),
    ]


def _unavailable(entry: Optional[Dict[str, Any]], platform: str) -> List[str]:
    return [
        _t(40, 220, "No %s statistics available for this run." % platform, size=14, fill=SECONDARY, family=DISPLAY_FONT),
        _t(40, 244, "Metrics appear only when the generated data provides them.", size=9, fill=MUTED),
        _t(40, 264, "Nothing is fabricated or carried over from an older run.", size=9, fill=MUTED),
    ]


def _document(prefix: str, title: str, description: str, body: Sequence[str], width: int = WIDTH, height: int = HEIGHT) -> str:
    return (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<svg xmlns="%s" viewBox="0 0 %d %d" width="%d" height="%d" role="img" aria-labelledby="%s-title %s-desc">\n'
        '<title id="%s-title">%s</title>\n'
        '<desc id="%s-desc">%s</desc>\n'
        "%s\n%s\n</svg>\n"
        % (
            SVG_NS,
            width,
            height,
            width,
            height,
            prefix,
            prefix,
            prefix,
            escape(title),
            prefix,
            escape(description),
            _defs(prefix),
            "\n".join(body),
        )
    )


# ---------------------------------------------------------------------------
# LeetCode
# ---------------------------------------------------------------------------


def _arc_segments(
    cx: float,
    cy: float,
    radius: float,
    thickness: float,
    values: Sequence[Tuple[str, float, str]],
    gap_degrees: float = 3.0,
) -> List[str]:
    positive = [(label, value, color) for label, value, color in values if value > 0]
    total = sum(value for _, value, _ in positive)
    if total <= 0:
        return [_c(cx, cy, radius, "none", stroke=BORDER, stroke_width=thickness)]
    usable = 360.0 - gap_degrees * len(positive)
    cursor = 0.0
    parts = []
    for _, value, color in positive:
        span = usable * (value / total)
        parts.append(
            _annular(cx, cy, radius - thickness / 2, radius + thickness / 2, cursor, cursor + span, color)
        )
        cursor += span + gap_degrees
    return parts


def _annular(
    cx: float,
    cy: float,
    inner: float,
    outer: float,
    start: float,
    end: float,
    fill: str,
    opacity: Optional[float] = None,
    title: Optional[str] = None,
) -> str:
    large = 1 if (end - start) > 180 else 0
    x1, y1 = _point(cx, cy, outer, start)
    x2, y2 = _point(cx, cy, outer, end)
    x3, y3 = _point(cx, cy, inner, end)
    x4, y4 = _point(cx, cy, inner, start)
    d = "M%s,%s A%s,%s 0 %d 1 %s,%s L%s,%s A%s,%s 0 %d 0 %s,%s Z" % (
        _n(x1), _n(y1), _n(outer), _n(outer), large, _n(x2), _n(y2),
        _n(x3), _n(y3), _n(inner), _n(inner), large, _n(x4), _n(y4),
    )
    return _p(d, fill, opacity=opacity, title=title)


def _point(cx: float, cy: float, radius: float, angle: float) -> Tuple[float, float]:
    radians = math.radians(angle - 90)
    return cx + radius * math.cos(radians), cy + radius * math.sin(radians)


def _render_leetcode(entry: Optional[Dict[str, Any]]) -> str:
    body = _frame("lc")
    body += _header(entry, "LeetCode")
    if not _has_data(entry):
        body += _unavailable(entry, "LeetCode")
        body += _footer()
        return _document("lc", "LeetCode profile figure", "LeetCode statistics or an explicit unavailable state.", body)

    metrics = _metrics(entry)
    solved = _integer(metrics.get("solved"))
    easy = _integer(metrics.get("easy"))
    medium = _integer(metrics.get("medium"))
    hard = _integer(metrics.get("hard"))
    acceptance = _display(metrics.get("acceptance_rate"), minimum=0, maximum=100, decimals=1)
    rank = _display_int(metrics.get("global_rank"))
    streak = _integer(metrics.get("streak_days"))
    active_days = _integer(metrics.get("total_active_days"))
    badges = _integer(metrics.get("badges_count"))
    active_badge = metrics.get("active_badge")

    if solved is not None:
        body.append(_t(40, 196, "{:,}".format(solved), size=86, family=DISPLAY_FONT, weight=700))
        body.append(_t(44, 222, "PROBLEMS SOLVED", size=9, fill=GOLD, spacing=2.6, weight=700))
    else:
        body.append(_t(40, 196, "n/a", size=86, family=DISPLAY_FONT, fill=MUTED))
        body.append(_t(44, 222, "PROBLEMS SOLVED · UNAVAILABLE", size=9, fill=MUTED, spacing=1.6))

    ring_cx, ring_cy, ring_r = 566.0, 178.0, 62.0
    difficulty_values = (
        ("Easy", easy, GOLD_LIGHT),
        ("Medium", medium, GOLD),
        ("Hard", hard, GOLD_DEEP),
    )
    ring_values = [
        (label, float(value), color)
        for label, value, color in difficulty_values
        if value is not None and value > 0
    ]
    body.extend(_arc_segments(ring_cx, ring_cy, ring_r, 12, ring_values, gap_degrees=4))
    body.append(_t(ring_cx, ring_cy - 2, "%s%%" % acceptance if acceptance else "n/a", size=22, anchor="middle", family=DISPLAY_FONT, weight=700))
    body.append(_t(ring_cx, ring_cy + 16, "ACCEPTANCE", size=7.5, fill=MUTED, anchor="middle", spacing=1.4))

    legend_y = 268
    for index, (label, value, color) in enumerate(difficulty_values):
        y = legend_y + index * 18
        body.append(_diamond(452, y - 3, 3.2, color))
        body.append(_t(464, y, label.upper(), size=8.5, fill=SECONDARY, spacing=1.0))
        body.append(_t(676, y, "{:,}".format(value) if value is not None else "n/a", size=10, anchor="end", family=DISPLAY_FONT, fill=TEXT))

    languages = metrics.get("languages")
    language_items: List[Tuple[str, int]] = []
    if isinstance(languages, dict):
        for name, count in languages.items():
            parsed = _integer(count)
            if parsed is not None:
                language_items.append((str(name), parsed))
    language_items.sort(key=lambda item: (-item[1], item[0]))

    body.append(_t(40, 324, "LANGUAGE SOLVES", size=8, fill=MUTED, spacing=1.8))
    if language_items:
        total = sum(count for _, count in language_items) or 1
        x = 40.0
        band_width = 640.0
        shades = [GOLD, GOLD_LIGHT, GOLD_DEEP, SLATE, VIOLET]
        for index, (_, count) in enumerate(language_items):
            segment = band_width * count / total
            body.append(_r(x, 334, max(1.0, segment - 2), 8, shades[index % len(shades)], rx=2, opacity=0.9))
            x += segment
        body.append(
            _t(
                40,
                360,
                " · ".join("%s %s" % (name, "{:,}".format(count)) for name, count in language_items),
                size=9,
                fill=SECONDARY,
            )
        )
    else:
        body.append(_t(40, 348, "unavailable", size=9, fill=MUTED))

    inline = []
    if rank:
        inline.append("#%s GLOBAL RANK" % rank)
    if streak is not None:
        inline.append("%s DAY STREAK" % streak)
    if active_days is not None:
        inline.append("%s ACTIVE DAYS" % active_days)
    body.append(_t(40, 388, "   ◇   ".join(inline) if inline else "activity metrics unavailable", size=8.5, fill=SECONDARY, spacing=0.8))

    body.append(_diamond(50, 395, 5, GOLD))
    badge_text = str(active_badge) if active_badge else "no active badge"
    suffix = " · %s badges" % badges if badges is not None else ""
    body.append(_t(62, 398, _truncate(badge_text, 42) + suffix, size=9, fill=GOLD if active_badge else MUTED))
    body += _footer()
    return _document("lc", "LeetCode profile figure", "LeetCode solved, difficulty, rank, activity and language statistics.", body)


# ---------------------------------------------------------------------------
# Codeforces
# ---------------------------------------------------------------------------


def _hexagon(cx: float, cy: float, radius: float) -> str:
    points = []
    for index in range(6):
        angle = math.radians(-90 + index * 60)
        points.append(
            "%s,%s" % (_n(cx + radius * math.cos(angle)), _n(cy + radius * math.sin(angle)))
        )
    return "M%s Z" % " L".join(points)


def _render_codeforces(entry: Optional[Dict[str, Any]]) -> str:
    body = _frame("cf", glow=(140, 80))
    body += _header(entry, "Codeforces")
    if not _has_data(entry):
        body += _unavailable(entry, "Codeforces")
        body += _footer()
        return _document("cf", "Codeforces profile figure", "Codeforces rating statistics or an explicit unavailable state.", body)

    metrics = _metrics(entry)
    rating = _display_int(metrics.get("rating"))
    max_rating = _display_int(metrics.get("max_rating"))
    rank = metrics.get("rank")
    max_rank = metrics.get("max_rank")
    solved = _display_int(metrics.get("solved"))

    cx, cy = 360.0, 214.0
    body.append(_p(_hexagon(cx, cy, 158), "url(#cf-panel)", stroke=BORDER, stroke_width=1))
    body.append(_p(_hexagon(cx, cy, 146), "none", stroke=GOLD_DEEP, stroke_width=0.8, opacity=0.6))
    body.append(_p(_hexagon(cx, cy, 120), "none", stroke=BORDER, stroke_width=0.8, opacity=0.7))

    body.append(_t(cx, cy + 6, rating or "n/a", size=96, family=DISPLAY_FONT, anchor="middle", weight=700))
    body.append(_t(cx, cy + 38, "CURRENT RATING", size=8.5, fill=GOLD, anchor="middle", spacing=3.0, weight=700))
    if rank:
        body.append(_t(cx, cy + 62, str(rank).upper(), size=11, fill=SECONDARY, anchor="middle", spacing=2.2))

    body.append(_t(cx, cy - 130, "MAXIMUM RATING", size=7.5, fill=MUTED, anchor="middle", spacing=1.8))
    body.append(_t(cx, cy - 108, max_rating or "n/a", size=22, family=DISPLAY_FONT, anchor="middle", fill=GOLD_LIGHT))
    if max_rank:
        body.append(_t(cx, cy - 88, str(max_rank).upper(), size=8, fill=MUTED, anchor="middle", spacing=1.4))

    rail_x = 92.0
    rail_top, rail_bottom = 140.0, 320.0
    body.append(_l(rail_x, rail_top, rail_x, rail_bottom, BORDER, 1))
    for step in range(7):
        y = rail_top + (rail_bottom - rail_top) * step / 6
        body.append(_l(rail_x - 5, y, rail_x + 5, y, BORDER, 1, 0.9))
    marker_y = (rail_top + rail_bottom) / 2
    body.append(_diamond(rail_x, marker_y, 8, "none", stroke=GOLD_LIGHT))
    body.append(_diamond(rail_x, marker_y, 4.5, GOLD))
    body.append(_t(rail_x - 16, marker_y - 8, "MAX", size=7.5, fill=MUTED, anchor="end", spacing=1.2))
    body.append(_t(rail_x - 16, marker_y + 18, "CURRENT", size=7.5, fill=GOLD, anchor="end", spacing=1.2))

    if solved:
        body.append(_t(40, 372, solved, size=30, family=DISPLAY_FONT, weight=700))
        body.append(_t(40, 390, "PROBLEMS SOLVED", size=8, fill=GOLD, spacing=2.0))
    else:
        body.append(_t(40, 372, "n/a", size=30, family=DISPLAY_FONT, fill=MUTED))
        body.append(_t(40, 390, "PROBLEMS SOLVED · UNAVAILABLE", size=8, fill=MUTED))

    body.append(_t(680, 390, "OFFICIAL API · OWN ACCOUNT", size=7.5, fill=MUTED, anchor="end", spacing=1.4))
    body += _footer()
    return _document("cf", "Codeforces profile figure", "Codeforces rating, rank and solved statistics.", body)


# ---------------------------------------------------------------------------
# CodeChef
# ---------------------------------------------------------------------------


def _render_codechef(entry: Optional[Dict[str, Any]]) -> str:
    body = _frame("cc", glow=(620, 150))
    body += _header(entry, "CodeChef")
    if not _has_data(entry):
        body += _unavailable(entry, "CodeChef")
        body += _footer()
        return _document("cc", "CodeChef profile figure", "CodeChef rating statistics or an explicit unavailable state.", body)

    metrics = _metrics(entry)
    rating = _display_int(metrics.get("rating"))
    max_rating = _display_int(metrics.get("max_rating"))
    stars = _integer(metrics.get("stars"))
    league = metrics.get("league")
    rank = _display_int(metrics.get("global_rank"))
    solved = _display_int(metrics.get("solved"))
    dsa_rating = _display_int(metrics.get("dsa_rating"))
    dsa_rank = _display_int(metrics.get("dsa_global_rank"))
    badges = [str(item) for item in metrics.get("badges", []) if isinstance(item, str)] if isinstance(metrics.get("badges"), list) else []

    body.append(_t(40, 200, rating or "n/a", size=82, family=DISPLAY_FONT, weight=700))
    body.append(_t(44, 226, "OVERALL RATING", size=9, fill=GOLD, spacing=2.6, weight=700))
    body.append(_t(44, 250, "MAX %s" % (max_rating or "n/a"), size=9, fill=SECONDARY))

    if stars is not None and stars > 0:
        for index in range(min(stars, 7)):
            body.append(_star(48 + index * 16, 272, 5.2, GOLD))
        body.append(_t(48 + min(stars, 7) * 16, 276, "%d STAR" % stars, size=8.5, fill=SECONDARY, spacing=1.0))
    else:
        body.append(_t(44, 276, "unrated", size=9, fill=MUTED))
    if league:
        body.append(_t(44, 294, str(league).upper(), size=8, fill=MUTED, spacing=1.4))

    dx, dy = 566.0, 200.0
    body.append(_p("M%s,%s L%s,%s L%s,%s L%s,%s Z" % (
        _n(dx), _n(dy - 86), _n(dx + 86), _n(dy), _n(dx), _n(dy + 86), _n(dx - 86), _n(dy)
    ), "url(#cc-panel)", stroke=BORDER, stroke_width=1))
    body.append(_p("M%s,%s L%s,%s L%s,%s L%s,%s Z" % (
        _n(dx), _n(dy - 72), _n(dx + 72), _n(dy), _n(dx), _n(dy + 72), _n(dx - 72), _n(dy)
    ), "none", stroke=GOLD_DEEP, stroke_width=0.8, opacity=0.7))
    body.append(_t(dx, dy - 50, "DSA MONDAY", size=7.5, fill=GOLD, anchor="middle", spacing=1.8))
    body.append(_t(dx, dy + 6, dsa_rating or "n/a", size=38, family=DISPLAY_FONT, anchor="middle", weight=700))
    body.append(_t(dx, dy + 30, "DSA RATING", size=7.5, fill=MUTED, anchor="middle", spacing=1.4))
    body.append(_t(dx, dy + 52, "RANK #%s" % dsa_rank if dsa_rank else "RANK n/a", size=8.5, fill=SECONDARY, anchor="middle"))

    body.append(_t(40, 334, "GLOBAL RANK", size=7.5, fill=MUTED, spacing=1.6))
    body.append(_t(40, 354, "#%s" % rank if rank else "n/a", size=18, family=DISPLAY_FONT))
    body.append(_t(190, 334, "PROBLEMS SOLVED", size=7.5, fill=MUTED, spacing=1.6))
    body.append(_t(190, 354, solved or "n/a", size=18, family=DISPLAY_FONT))

    body.append(_t(352, 334, "BADGES", size=7.5, fill=MUTED, spacing=1.6))
    if badges:
        for index, badge in enumerate(badges[:2]):
            y = 350 + index * 18
            body.append(_diamond(358, y - 3, 3, GOLD))
            body.append(_t(368, y, _truncate(badge, 40), size=8.5, fill=SECONDARY))
    else:
        body.append(_t(352, 350, "none listed", size=8.5, fill=MUTED))

    body += _footer()
    return _document("cc", "CodeChef profile figure", "CodeChef overall and DSA rating, rank, solved and badges.", body)


# ---------------------------------------------------------------------------
# HackerRank
# ---------------------------------------------------------------------------


def _render_hackerrank(entry: Optional[Dict[str, Any]]) -> str:
    body = _frame("hr", glow=(520, 110))
    body += _header(entry, "HackerRank")
    if not _has_data(entry):
        body += _unavailable(entry, "HackerRank")
        body += _footer()
        return _document("hr", "HackerRank profile figure", "HackerRank skill statistics or an explicit unavailable state.", body)

    metrics = _metrics(entry)
    challenges = _display_int(metrics.get("total_challenges_solved"))
    total_stars = _display_int(metrics.get("total_stars"))
    badges = metrics.get("skill_badges") if isinstance(metrics.get("skill_badges"), dict) else {}

    body.append(_t(40, 160, challenges or "n/a", size=52, family=DISPLAY_FONT, weight=700))
    body.append(_t(44, 180, "CHALLENGES SOLVED", size=8, fill=GOLD, spacing=2.0))
    body.append(_t(680, 152, total_stars or "n/a", size=34, family=DISPLAY_FONT, anchor="end", fill=GOLD_LIGHT, weight=700))
    body.append(_t(680, 172, "TOTAL STARS", size=8, fill=SECONDARY, anchor="end", spacing=1.8))

    skills = (
        ("Problem Solving", "problem_solving_stars"),
        ("C++", "cpp_stars"),
        ("Java", "java_stars"),
        ("Python", "python_stars"),
        ("SQL", "sql_stars"),
    )
    for index, (name, fallback) in enumerate(skills):
        row = 204 + index * 32
        record = _skill(badges, name)
        stars = _integer(record.get("stars")) if record else None
        if stars is None:
            stars = _integer(metrics.get(fallback))
        if stars is not None and (stars < 0 or stars > 6):
            stars = None
        solved = _display_int(record.get("solved")) if record else None
        rank = _display_int(record.get("rank")) if record else None
        points = _display(record.get("points"), minimum=0) if record else None
        highlight = name == "SQL"

        body.append(_l(40, row - 10, 680, row - 10, BORDER, 1, 0.5))
        body.append(_t(40, row, name, size=11.5, weight=700, fill=GOLD_LIGHT if highlight else TEXT))
        if stars is None:
            body.append(_t(190, row, "unrated", size=8.5, fill=MUTED))
        elif stars == 0:
            body.append(_t(190, row, "no stars", size=8.5, fill=MUTED))
        else:
            for star_index in range(stars):
                body.append(_star(194 + star_index * 13, row - 4, 5.0, GOLD))
        body.append(_t(470, row, ("%s solved" % solved) if solved else "n/a solved", size=9.5, anchor="end", fill=SECONDARY))
        body.append(_t(680, row, ("#%s" % rank) if rank else "rank n/a", size=9.5, anchor="end", fill=GOLD if highlight else MUTED))
        if points:
            body.append(_t(40, row + 12, "%s pts" % points, size=7.8, fill=MUTED))

    verified = metrics.get("verified_skills")
    verified = [str(item) for item in verified] if isinstance(verified, list) else []
    body.append(_t(40, 358, "VERIFIED", size=7.5, fill=MUTED, spacing=1.6))
    x = 100.0
    for item in verified[:4]:
        label = _truncate(item, 18)
        width = max(36.0, len(label) * 5.4 + 14)
        body.append(_r(x, 362, width, 16, "none", rx=8, stroke=BORDER, stroke_width=1))
        body.append(_t(x + width / 2, 373, label, size=8, fill=SECONDARY, anchor="middle"))
        x += width + 6
    if len(verified) > 4:
        body.append(_t(x + 2, 373, "+%d" % (len(verified) - 4), size=8, fill=MUTED))

    track_ranks = metrics.get("track_ranks")
    if isinstance(track_ranks, dict):
        covered = {"problem solving", "c++", "java", "python", "sql", "tutorials"}
        extras = []
        for track_name, track_value in sorted(track_ranks.items()):
            if str(track_name).lower() in covered or not isinstance(track_value, dict):
                continue
            track_rank = _display_int(track_value.get("rank"))
            if track_rank:
                extras.append("%s #%s" % (_truncate(track_name, 20), track_rank))
        if extras:
            body.append(_t(40, 394, "TRACK RANKS · " + " · ".join(extras[:3]), size=7.8, fill=MUTED))

    body += _footer()
    return _document("hr", "HackerRank profile figure", "HackerRank skill stars, solved counts and ranks.", body)


def _skill(badges: Dict[str, Any], name: str) -> Optional[Dict[str, Any]]:
    wanted = name.lower()
    for key, value in badges.items():
        if str(key).lower() == wanted and isinstance(value, dict):
            return value
    return None


# ---------------------------------------------------------------------------
# HackerEarth
# ---------------------------------------------------------------------------


def _render_hackerearth(entry: Optional[Dict[str, Any]]) -> str:
    body = _frame("he", glow=(540, 90))
    body += _header(entry, "HackerEarth")
    if not _has_data(entry):
        body += _unavailable(entry, "HackerEarth")
        body += _footer()
        return _document("he", "HackerEarth profile figure", "HackerEarth statistics or an explicit unavailable state.", body)

    metrics = _metrics(entry)
    points = _display_int(metrics.get("points"))
    solved = _display_int(metrics.get("solved"))
    submissions = _display_int(metrics.get("submissions"))
    badge_count = _display_int(metrics.get("badges_count"))
    badges = [str(item) for item in metrics.get("badges", []) if isinstance(item, str)] if isinstance(metrics.get("badges"), list) else []

    cx, cy, radius = 190.0, 220.0, 104.0
    body.append(_c(cx, cy, radius, "url(#he-panel)", stroke=BORDER))
    body.append(_c(cx, cy, radius - 10, "none", stroke=GOLD_DEEP, stroke_width=0.8, opacity=0.7))
    body.append(_c(cx, cy, radius - 30, "none", stroke=BORDER, stroke_width=0.8))
    body.append(_t(cx, cy + 4, points or "n/a", size=46, family=DISPLAY_FONT, anchor="middle", weight=700))
    body.append(_t(cx, cy + 28, "POINTS", size=8.5, fill=GOLD, anchor="middle", spacing=2.6))
    body.append(_t(cx, cy + 48, "HACKEREARTH", size=7, fill=MUTED, anchor="middle", spacing=1.6))

    if badges:
        for index in range(min(len(badges), 18)):
            angle = math.radians(-90 + index * (360 / max(len(badges), 1)))
            bx = cx + (radius - 20) * math.cos(angle)
            by = cy + (radius - 20) * math.sin(angle)
            body.append(_c(bx, by, 2.2, GOLD, opacity=0.85))

    body.append(_t(348, 176, solved or "n/a", size=34, family=DISPLAY_FONT, weight=700))
    body.append(_t(350, 194, "PROBLEMS SOLVED", size=8, fill=GOLD, spacing=1.8))
    body.append(_t(348, 226, submissions or "n/a", size=26, family=DISPLAY_FONT, fill=GOLD_LIGHT))
    body.append(_t(350, 242, "SUBMISSIONS", size=8, fill=SECONDARY, spacing=1.6))
    body.append(_t(348, 274, badge_count or "n/a", size=26, family=DISPLAY_FONT, fill=GOLD_LIGHT))
    body.append(_t(350, 290, "BADGES", size=8, fill=SECONDARY, spacing=1.6))

    body.append(_t(348, 330, "EARNED BADGES", size=7.5, fill=MUTED, spacing=1.6))
    if badges:
        for index, badge in enumerate(badges[:6]):
            column = index % 2
            row = index // 2
            x = 348 + column * 170
            y = 348 + row * 16
            body.append(_diamond(x - 4, y - 3, 2.4, GOLD))
            body.append(_t(x + 6, y, _truncate(badge, 24), size=8.2, fill=SECONDARY))
        if len(badges) > 6:
            body.append(_t(348, 402, "+%d more" % (len(badges) - 6), size=8, fill=MUTED))
    else:
        body.append(_t(348, 350, "none listed", size=8.5, fill=MUTED))

    body += _footer()
    return _document("he", "HackerEarth profile figure", "HackerEarth points, solved, submissions and badges.", body)


# ---------------------------------------------------------------------------
# GeeksforGeeks
# ---------------------------------------------------------------------------


def _render_geeksforgeeks(entry: Optional[Dict[str, Any]]) -> str:
    body = _frame("gfg", glow=(120, 90))
    body += _header(entry, "GeeksforGeeks")
    if not _has_data(entry):
        body += _unavailable(entry, "GeeksforGeeks")
        body += _footer()
        return _document("gfg", "GeeksforGeeks profile figure", "GeeksforGeeks statistics or an explicit unavailable state.", body)

    metrics = _metrics(entry)
    score = _display_int(metrics.get("coding_score"))
    solved = _display_int(metrics.get("solved"))
    basic = _integer(metrics.get("basic_solved"))
    easy = _integer(metrics.get("easy_solved"))
    medium = _integer(metrics.get("medium_solved"))
    hard = _integer(metrics.get("hard_solved"))
    current = _integer(metrics.get("current_streak_days"))
    longest = _integer(metrics.get("longest_streak_days"))
    potd = _integer(metrics.get("potd_solved"))
    active_days = _integer(metrics.get("active_days_2026"))
    monthly = _display_int(metrics.get("monthly_score"))
    submissions = _display_int(metrics.get("submissions_2026"))

    cx, cy, radius = 196.0, 240.0, 112.0
    body.append(_p(
        "M%s,%s A%s,%s 0 0 1 %s,%s" % (
            _n(cx - radius), _n(cy), _n(radius), _n(radius), _n(cx + radius), _n(cy)
        ),
        "none", stroke=BORDER, stroke_width=10,
    ))
    body.append(_p(
        "M%s,%s A%s,%s 0 0 1 %s,%s" % (
            _n(cx - radius), _n(cy), _n(radius), _n(radius), _n(cx + radius), _n(cy)
        ),
        "none", stroke="url(#gfg-metal)", stroke_width=2,
    ))
    for tick in range(9):
        angle = math.radians(180 + tick * 22.5)
        x1 = cx + (radius - 8) * math.cos(angle)
        y1 = cy + (radius - 8) * math.sin(angle)
        x2 = cx + (radius - 16) * math.cos(angle)
        y2 = cy + (radius - 16) * math.sin(angle)
        body.append(_l(x1, y1, x2, y2, GOLD_DEEP, 1, 0.8))
    body.append(_t(cx, cy - 18, score or "n/a", size=52, family=DISPLAY_FONT, anchor="middle", weight=700))
    body.append(_t(cx, cy + 6, "CODING SCORE", size=8.5, fill=GOLD, anchor="middle", spacing=2.2))
    body.append(_t(cx, cy + 30, ("%s PROBLEMS" % solved) if solved else "PROBLEMS n/a", size=9, fill=SECONDARY, anchor="middle"))

    columns = (
        ("BASIC", basic, SLATE),
        ("EASY", easy, GOLD_LIGHT),
        ("MEDIUM", medium, GOLD),
        ("HARD", hard, CORAL),
    )
    valid = [value for _, value, _ in columns if value is not None]
    max_value = max(valid) if valid else 1
    base_y = 330.0
    body.append(_t(370, 158, "DIFFICULTY DISTRIBUTION", size=7.5, fill=MUTED, spacing=1.6))
    for index, (label, value, color) in enumerate(columns):
        x = 372 + index * 76
        height = 122.0 * (value / max_value) if value else 0.0
        body.append(_r(x, base_y - 122, 42, 122, "#141416", rx=3, stroke=BORDER, stroke_width=1))
        if height > 0:
            body.append(_r(x, base_y - height, 42, height, color, rx=3, opacity=0.9))
        body.append(_t(x + 21, base_y + 16, label, size=7, fill=MUTED, anchor="middle", spacing=0.8))
        body.append(_t(x + 21, base_y + 30, ("{:,}".format(value)) if value is not None else "n/a", size=10, anchor="middle", family=DISPLAY_FONT))

    activity = []
    if active_days is not None:
        activity.append("%s ACTIVE DAYS" % active_days)
    if current is not None:
        activity.append("%s CURRENT STREAK" % current)
    if longest is not None:
        activity.append("%s LONGEST" % longest)
    if potd is not None:
        activity.append("%s POTD" % potd)
    body.append(_t(40, 372, "   ◇   ".join(activity) if activity else "activity metrics unavailable", size=8.2, fill=SECONDARY, spacing=0.6))

    extra = []
    if monthly:
        extra.append("MONTHLY SCORE %s" % monthly)
    if submissions:
        extra.append("2026 SUBMISSIONS %s" % submissions)
    body.append(_t(40, 394, "   ◇   ".join(extra) if extra else "monthly/annual metrics unavailable", size=8.2, fill=MUTED, spacing=0.6))

    body += _footer()
    return _document("gfg", "GeeksforGeeks profile figure", "GeeksforGeeks coding score, difficulty, streaks and practice statistics.", body)


# ---------------------------------------------------------------------------
# Topic & Skill Mastery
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


def ring_segments(entries: Sequence[Dict[str, Any]], gap_budget: float = 72.0) -> List[Dict[str, Any]]:
    """
    Compute proportional ring segments for one tier.

    Angular spans are proportional to each topic's solved count after equal
    inter-segment gaps; the gap total is capped so tiny rings stay readable.
    """
    positive = [entry for entry in entries if entry["count"] > 0]
    total = sum(entry["count"] for entry in positive)
    if total <= 0 or not positive:
        return []
    gap = min(1.2, gap_budget / max(len(positive), 1))
    available = 360.0 - gap * len(positive)
    cursor = 0.0
    segments = []
    for entry in positive:
        span = available * entry["count"] / total
        segments.append(
            {
                "name": entry["name"],
                "count": entry["count"],
                "start": cursor,
                "end": cursor + span,
            }
        )
        cursor += span + gap
    return segments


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
    """Global top topics, de-duplicated by name keeping the highest count."""
    by_name: Dict[str, Dict[str, Any]] = {}
    for tier in TIER_ORDER:
        for entry in topics.get(tier, []):
            key = entry["name"].lower()
            candidate = {"name": entry["name"], "count": entry["count"], "tier": tier}
            if key not in by_name or candidate["count"] > by_name[key]["count"]:
                by_name[key] = candidate
    ranked = sorted(by_name.values(), key=lambda item: (-item["count"], item["name"].lower()))
    return ranked[:limit]


def _render_mastery(entry: Optional[Dict[str, Any]]) -> str:
    width, height = MASTERY_WIDTH, MASTERY_HEIGHT
    body = _frame("tm", width=width, height=height, glow=(700, 130))
    body += _header(entry, "LeetCode · Topic & Skill Mastery", width=width)

    topics = _normalize_topics(_metrics(entry))
    total = sum(topic["count"] for tier in TIER_ORDER for topic in topics.get(tier, []))

    cx, cy = width / 2.0, 350.0
    radii = {"fundamental": (104, 126), "intermediate": (138, 160), "advanced": (172, 194)}

    if total <= 0:
        body.append(_c(cx, cy, 194, "none", stroke=BORDER, stroke_width=1))
        body.append(_c(cx, cy, 126, "none", stroke=BORDER, stroke_width=1))
        body.append(_t(cx, cy - 6, "Topic data unavailable", size=20, family=DISPLAY_FONT, anchor="middle", fill=SECONDARY))
        body.append(_t(cx, cy + 18, "This run returned no tag problem counts.", size=9, fill=MUTED, anchor="middle"))
        body.append(_t(cx, cy + 34, "No stale or fabricated segments are shown.", size=9, fill=MUTED, anchor="middle"))
    else:
        for tier in TIER_ORDER:
            inner, outer = radii[tier]
            segments = ring_segments(topics.get(tier, []))
            if not segments:
                body.append(_c(cx, cy, (inner + outer) / 2, "none", stroke=BORDER, stroke_width=outer - inner, opacity=0.5))
                continue
            for index, segment in enumerate(segments):
                opacity = (1.0, 0.82, 0.66)[index % 3]
                body.append(
                    _annular(
                        cx, cy, inner, outer,
                        segment["start"], segment["end"],
                        TIER_COLORS[tier], opacity=opacity,
                        title="%s · %s · %d" % (tier.capitalize(), segment["name"], segment["count"]),
                    )
                )

        body.append(_t(cx, cy - 30, "LEETCODE", size=8, fill=GOLD, anchor="middle", spacing=2.4))
        body.append(_t(cx, cy + 6, "{:,}".format(total), size=48, family=DISPLAY_FONT, anchor="middle", weight=700))
        body.append(_t(cx, cy + 26, "TOPIC-TAGGED SOLVES", size=8, fill=SECONDARY, anchor="middle", spacing=1.6))
        body.append(_t(cx, cy + 42, "not unique problems", size=7.5, fill=MUTED, anchor="middle"))

        legend_y = 560
        for index, tier in enumerate(TIER_ORDER):
            x = 70 + index * 280
            body.append(_c(x, legend_y - 3, 4, TIER_COLORS[tier]))
            body.append(_t(x + 12, legend_y, tier.upper(), size=8.5, fill=SECONDARY, spacing=1.4))

        summary = tier_summary(topics)
        for index, tier in enumerate(TIER_ORDER):
            x = 70 + index * 280
            info = summary[tier]
            body.append(_t(x, 596, "{:,}".format(info["total"]), size=26, family=DISPLAY_FONT, weight=700))
            body.append(_t(x, 614, "%d TOPICS" % info["topics"], size=7.5, fill=MUTED, spacing=1.2))
            if info["top"]:
                body.append(_t(x, 634, _truncate("%s · %d" % (info["top"]["name"], info["top"]["count"]), 30), size=8.5, fill=SECONDARY))
            else:
                body.append(_t(x, 634, "no topics", size=8.5, fill=MUTED))

        body.append(_t(70, 690, "TOP 3 TOPICS", size=8.5, fill=GOLD, spacing=2.0, weight=700))
        ranked = top_topics(topics)
        for index, item in enumerate(ranked):
            y = 720 + index * 46
            share = (item["count"] / total * 100.0) if total else 0.0
            body.append(_t(70, y, "%02d" % (index + 1), size=16, family=DISPLAY_FONT, fill=GOLD))
            body.append(_t(112, y, _truncate(item["name"], 34), size=12, fill=TEXT))
            body.append(_t(420, y, item["tier"].capitalize(), size=8, fill=MUTED, spacing=1.0))
            body.append(_t(828, y, "%d · %.1f%%" % (item["count"], share), size=11, family=DISPLAY_FONT, anchor="end"))
            body.append(_l(112, y + 10, 828, y + 10, BORDER, 1, 0.6))
            body.append(_l(112, y + 10, 112 + (828 - 112) * share / 100.0, y + 10, TIER_COLORS[item["tier"]], 1.6, 0.9))

    body += _footer(width=width, height=height)
    return _document(
        "tm",
        "Topic and skill mastery",
        "Concentric topic rings from LeetCode tag problem counts; topic solves are associations, not unique problems.",
        body,
        width=width,
        height=height,
    )


# ---------------------------------------------------------------------------
# Registry, validation and writing
# ---------------------------------------------------------------------------


PLATFORM_RENDERERS: Dict[str, Callable[[Optional[Dict[str, Any]]], str]] = {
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
        entry = _entry(data, name)
        visuals["platforms/%s.svg" % name] = renderer(entry)
    visuals[MASTERY_FILENAME] = _render_mastery(_entry(data, "leetcode"))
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
    """
    Generate, validate and atomically write all seven assets.

    Nothing is written unless every asset generates and validates.
    """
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
        descriptor, temporary = tempfile.mkstemp(
            prefix=".visual-", suffix=".svg", dir=str(target.parent)
        )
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
            "Generate the premium platform figures and topic mastery chart from "
            "the external statistics JSON contract."
        ),
    )
    parser.add_argument(
        "--input",
        type=Path,
        default=Path("docs/generated/external-stats.json"),
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path("docs/generated"),
    )
    parser.add_argument(
        "--validate",
        action="store_true",
        help="Validate the seven expected assets under --output-dir and exit.",
    )
    return parser


def main(argv=None) -> int:
    args = build_parser().parse_args(argv)
    try:
        if args.validate:
            validated = validate_visual_directory(args.output_dir)
            for path in validated:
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
