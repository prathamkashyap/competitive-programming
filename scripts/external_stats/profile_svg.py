"""
Deterministic SVG dashboard for LeetCode and HackerRank profile statistics.

The generator reads the generated external-statistics JSON contract. It never
retrieves platform data, never reads screenshots, and never combines solved
counts across platforms.

Usage:
    python3 -m scripts.external_stats.profile_svg \
        --input docs/generated/external-stats.json \
        --output docs/generated/coding-profile.svg
"""

import argparse
import json
import math
import os
import sys
import tempfile
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Tuple
from xml.etree import ElementTree
from xml.sax.saxutils import escape, quoteattr

SVG_NS = "http://www.w3.org/2000/svg"
VIEWBOX = "0 0 1200 680"
WIDTH = 1200
HEIGHT = 680

BODY_FONT = "'Segoe UI', 'Helvetica Neue', Arial, sans-serif"
MONO_FONT = "ui-monospace, 'SFMono-Regular', Menlo, Consolas, monospace"

COLORS = {
    "background_top": "#061426",
    "background_bottom": "#0a2440",
    "card": "#0c2745",
    "card_border": "#1b4c70",
    "tile": "#0a2340",
    "tile_border": "#17466a",
    "text": "#e8f4fb",
    "muted": "#8fb4cc",
    "faint": "#557b96",
    "turquoise": "#2ee6c8",
    "ocean": "#3da9fc",
    "deep": "#1466a8",
    "gold": "#f2c14e",
    "coral": "#ff8a8a",
    "amber": "#f0b429",
}

EASY = COLORS["turquoise"]
MEDIUM = COLORS["ocean"]
HARD = COLORS["coral"]

STAR_PATH = (
    "M0,-5 L1.18,-1.62 L4.76,-1.55 L1.91,0.59 "
    "L2.94,4.05 L0,2 L-2.94,4.05 L-1.91,0.59 L-4.76,-1.55 L-1.18,-1.62 Z"
)

_UNAVAILABLE_STATUSES = {"failed", "unavailable", "unconfigured"}


class ProfileSvgError(Exception):
    """Raised when input data cannot produce a safe dashboard."""


class SvgValidationError(ProfileSvgError):
    """Raised when generated SVG fails structural or safety checks."""


def _finite_number(value: Any) -> Optional[float]:
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        return None
    number = float(value)
    if not math.isfinite(number):
        return None
    return number


def _number(value: Any, minimum: Optional[float] = None) -> Optional[float]:
    number = _finite_number(value)
    if number is None:
        return None
    if minimum is not None and number < minimum:
        return None
    return number


def _integer(value: Any, minimum: Optional[float] = 0) -> Optional[int]:
    number = _number(value, minimum=minimum)
    if number is None:
        return None
    return int(round(number))


def _format_number(value: Any, decimals: Optional[int] = None) -> Optional[str]:
    number = _finite_number(value)
    if number is None:
        return None
    if decimals is not None:
        return ("%." + str(decimals) + "f") % number
    if number.is_integer():
        return "{:,}".format(int(number))
    return ("%.2f" % number).rstrip("0").rstrip(".")


def _display(
    value: Any,
    minimum: Optional[float] = None,
    maximum: Optional[float] = None,
    decimals: Optional[int] = None,
) -> Optional[str]:
    """Format a bounded numeric value, or None when invalid."""
    number = _number(value, minimum=minimum)
    if number is None:
        return None
    if maximum is not None and number > maximum:
        return None
    return _format_number(number, decimals=decimals)


def _metric(entry: Optional[Dict[str, Any]], key: str) -> Any:
    if not isinstance(entry, dict):
        return None
    metrics = entry.get("metrics")
    if not isinstance(metrics, dict):
        return None
    return metrics.get(key)


def _find_platform(data: Sequence[Any], name: str) -> Optional[Dict[str, Any]]:
    wanted = name.strip().lower()
    for item in data:
        if isinstance(item, dict) and str(item.get("platform", "")).strip().lower() == wanted:
            return item
    return None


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


def _attr_number(value: float) -> str:
    number = float(value)
    if number.is_integer():
        return str(int(number))
    return ("%.2f" % number).rstrip("0").rstrip(".")


def _text(
    x: float,
    y: float,
    value: Any,
    size: float = 12,
    fill: str = COLORS["text"],
    weight: int = 400,
    anchor: str = "start",
    family: str = BODY_FONT,
    letter_spacing: Optional[float] = None,
    opacity: Optional[float] = None,
) -> str:
    attributes = [
        'x="%s"' % _attr_number(x),
        'y="%s"' % _attr_number(y),
        "font-family=%s" % quoteattr(family),
        'font-size="%s"' % _attr_number(size),
        "fill=%s" % quoteattr(fill),
    ]
    if weight != 400:
        attributes.append('font-weight="%d"' % weight)
    if anchor != "start":
        attributes.append("text-anchor=%s" % quoteattr(anchor))
    if letter_spacing is not None:
        attributes.append('letter-spacing="%s"' % _attr_number(letter_spacing))
    if opacity is not None:
        attributes.append('opacity="%s"' % _attr_number(opacity))
    return "<text %s>%s</text>" % (" ".join(attributes), escape(str(value)))


def _link_text(
    x: float,
    y: float,
    href: str,
    value: str,
    size: float = 12,
    fill: str = COLORS["muted"],
) -> str:
    return (
        '<text x="%s" y="%s" font-family=%s font-size="%s" fill=%s>'
        "<a href=%s>%s</a></text>"
        % (
            _attr_number(x),
            _attr_number(y),
            quoteattr(BODY_FONT),
            _attr_number(size),
            quoteattr(fill),
            quoteattr(href),
            escape(str(value)),
        )
    )


def _rect(
    x: float,
    y: float,
    width: float,
    height: float,
    fill: str,
    rx: float = 0,
    stroke: Optional[str] = None,
    stroke_width: Optional[float] = None,
    opacity: Optional[float] = None,
) -> str:
    attributes = [
        'x="%s"' % _attr_number(x),
        'y="%s"' % _attr_number(y),
        'width="%s"' % _attr_number(max(0.0, width)),
        'height="%s"' % _attr_number(max(0.0, height)),
        "fill=%s" % quoteattr(fill),
    ]
    if rx:
        attributes.append('rx="%s"' % _attr_number(rx))
    if stroke:
        attributes.append("stroke=%s" % quoteattr(stroke))
    if stroke_width is not None:
        attributes.append('stroke-width="%s"' % _attr_number(stroke_width))
    if opacity is not None:
        attributes.append('opacity="%s"' % _attr_number(opacity))
    return "<rect %s/>" % " ".join(attributes)


def _circle(
    cx: float,
    cy: float,
    radius: float,
    fill: str,
    opacity: Optional[float] = None,
) -> str:
    attributes = [
        'cx="%s"' % _attr_number(cx),
        'cy="%s"' % _attr_number(cy),
        'r="%s"' % _attr_number(radius),
        "fill=%s" % quoteattr(fill),
    ]
    if opacity is not None:
        attributes.append('opacity="%s"' % _attr_number(opacity))
    return "<circle %s/>" % " ".join(attributes)


def _line(
    x1: float,
    y1: float,
    x2: float,
    y2: float,
    stroke: str,
    stroke_width: float = 1,
    opacity: Optional[float] = None,
) -> str:
    attributes = [
        'x1="%s"' % _attr_number(x1),
        'y1="%s"' % _attr_number(y1),
        'x2="%s"' % _attr_number(x2),
        'y2="%s"' % _attr_number(y2),
        "stroke=%s" % quoteattr(stroke),
        'stroke-width="%s"' % _attr_number(stroke_width),
    ]
    if opacity is not None:
        attributes.append('opacity="%s"' % _attr_number(opacity))
    return "<line %s/>" % " ".join(attributes)


def _star(cx: float, cy: float, scale: float = 0.9, fill: str = COLORS["gold"]) -> str:
    return (
        '<path d="%s" transform="translate(%s %s) scale(%s)" fill=%s/>'
        % (
            STAR_PATH,
            _attr_number(cx),
            _attr_number(cy),
            _attr_number(scale),
            quoteattr(fill),
        )
    )


def _stars(x: float, y: float, count: int) -> List[str]:
    return [_star(x + index * 12.0, y) for index in range(count)]


def _icon_bars(x: float, y: float, color: str) -> List[str]:
    return [
        _rect(x, y + 6, 3, 5, color, rx=1),
        _rect(x + 5, y + 3, 3, 8, color, rx=1),
        _rect(x + 10, y, 3, 11, color, rx=1),
    ]


def _icon_target(x: float, y: float, color: str) -> List[str]:
    return [
        _circle(x + 6, y + 6, 5.5, "none"),
        "<circle cx=\"%s\" cy=\"%s\" r=\"5.5\" fill=\"none\" stroke=%s stroke-width=\"1.4\"/>"
        % (_attr_number(x + 6), _attr_number(y + 6), quoteattr(color)),
        _circle(x + 6, y + 6, 2, color),
    ]


def _icon_flame(x: float, y: float, color: str) -> List[str]:
    path = (
        "M6,0 C7.5,3 10,4 10,7.5 A4,4 0 0 1 2,7.5 C2,5 3.5,4 4,1.5 "
        "C4.5,3 5,3.5 6,4 C6.5,2.5 6.5,1 6,0 Z"
    )
    return [
        '<path d="%s" transform="translate(%s %s)" fill=%s/>'
        % (path, _attr_number(x), _attr_number(y), quoteattr(color))
    ]


def _icon_calendar(x: float, y: float, color: str) -> List[str]:
    return [
        _rect(x, y + 2, 12, 10, "none", rx=2, stroke=color, stroke_width=1.3),
        _line(x + 3, y + 5.5, x + 9, y + 5.5, color, 1.1),
        _line(x + 4, y + 2, x + 4, y + 0.5, color, 1.2),
        _line(x + 8, y + 2, x + 8, y + 0.5, color, 1.2),
    ]


def _icon_code(x: float, y: float, color: str) -> List[str]:
    return [
        '<path d="M5 2 L1 6 L5 10" fill="none" stroke="%s" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/>'
        % color,
        '<path d="M9 2 L13 6 L9 10" fill="none" stroke="%s" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"/>'
        % color,
    ]


def _pill(
    right: float,
    top: float,
    label: str,
    fill: str,
    stroke: str,
    text_fill: str,
) -> Tuple[str, float]:
    width = max(62.0, len(label) * 6.4 + 16)
    left = right - width
    svg = [
        _rect(left, top, width, 20, fill, rx=10, stroke=stroke, stroke_width=1),
        _text(
            left + width / 2,
            top + 13.5,
            label,
            size=8.5,
            fill=text_fill,
            weight=700,
            anchor="middle",
            letter_spacing=0.8,
        ),
    ]
    return "\n".join(svg), left - 8


def _source_label(entry: Optional[Dict[str, Any]]) -> Tuple[str, str, str]:
    source_type = str((entry or {}).get("source_type") or "").lower()
    if source_type == "live":
        return "LIVE", "#0d3b36", COLORS["turquoise"]
    if source_type in ("screenshot_snapshot", "snapshot"):
        return "SNAPSHOT", "#102f4a", COLORS["ocean"]
    return "SOURCE ?", "#152b3a", COLORS["muted"]


def _status_label(entry: Optional[Dict[str, Any]]) -> Tuple[str, str, str]:
    status = str((entry or {}).get("status") or "unavailable").lower()
    if status == "success":
        return "SUCCESS", "#0d3b36", COLORS["turquoise"]
    if status == "partial":
        return "PARTIAL", "#3a2f10", COLORS["amber"]
    if status == "failed":
        return "FAILED", "#3b1717", COLORS["coral"]
    if status == "unconfigured":
        return "UNCONFIGURED", "#152b3a", COLORS["muted"]
    return "UNAVAILABLE", "#152b3a", COLORS["muted"]


def _platform_header(
    entry: Optional[Dict[str, Any]],
    x: float,
    y: float,
    width: float,
    name: str,
) -> List[str]:
    left = x + 24
    right = x + width - 24
    lines = [_text(left, y + 36, name, size=22, weight=700)]

    username = (entry or {}).get("username")
    profile_url = (entry or {}).get("profile_url")
    handle = "@%s" % username if username else "handle unavailable"

    if isinstance(profile_url, str) and profile_url:
        display_url = profile_url.split("://", 1)[-1].rstrip("/")
        lines.append(
            _link_text(
                left,
                y + 57,
                profile_url,
                "%s · %s" % (handle, display_url),
            )
        )
    else:
        lines.append(_text(left, y + 57, handle, size=12, fill=COLORS["muted"]))

    source_label, source_fill, source_text = _source_label(entry)
    status_label, status_fill, status_text = _status_label(entry)
    pill_svg, remaining = _pill(
        right, y + 18, status_label, status_fill, status_text, status_text
    )
    lines.append(pill_svg)
    pill_svg, _ = _pill(
        remaining, y + 18, source_label, source_fill, source_text, source_text
    )
    lines.append(pill_svg)

    timestamp = _format_timestamp((entry or {}).get("retrieved_at"))
    prefix = (
        "Snapshot verified"
        if str((entry or {}).get("source_type") or "").lower() != "live"
        else "Last retrieved"
    )
    lines.append(
        _text(
            left,
            y + 78,
            "%s %s" % (prefix, timestamp) if timestamp else "Retrieval timestamp unavailable",
            size=10,
            fill=COLORS["faint"],
            family=MONO_FONT,
        )
    )
    lines.append(_line(left, y + 92, right, y + 92, COLORS["card_border"], 1, 0.8))
    return lines


def _card(x: float, y: float, width: float, height: float) -> str:
    return _rect(
        x,
        y,
        width,
        height,
        COLORS["card"],
        rx=18,
        stroke=COLORS["card_border"],
        stroke_width=1,
    )


def _metric_tile(
    x: float,
    y: float,
    width: float,
    height: float,
    label: str,
    value: str,
    icon: List[str],
) -> List[str]:
    lines = [
        _rect(
            x,
            y,
            width,
            height,
            COLORS["tile"],
            rx=9,
            stroke=COLORS["tile_border"],
            stroke_width=1,
        ),
        _text(
            x + 36,
            y + 18,
            label.upper(),
            size=8.5,
            fill=COLORS["muted"],
            letter_spacing=0.8,
        ),
        _text(x + 36, y + 36, value, size=15, weight=700),
    ]
    lines.extend(icon)
    return lines


def _platform_has_data(entry: Optional[Dict[str, Any]]) -> bool:
    if not isinstance(entry, dict):
        return False
    if str(entry.get("status") or "").lower() in _UNAVAILABLE_STATUSES:
        return False
    metrics = entry.get("metrics")
    return isinstance(metrics, dict) and bool(metrics)


def _leetcode_panel(entry: Optional[Dict[str, Any]], x: float, y: float, width: float, height: float) -> List[str]:
    lines = [_card(x, y, width, height)]
    lines.extend(_platform_header(entry, x, y, width, "LeetCode"))
    left = x + 24
    right = x + width - 24

    if not _platform_has_data(entry):
        lines.append(
            _text(
                left,
                y + 150,
                "No LeetCode statistics available for this run.",
                size=13,
                fill=COLORS["muted"],
            )
        )
        lines.append(
            _text(
                left,
                y + 172,
                "Metrics are shown only when the generated data provides them.",
                size=10,
                fill=COLORS["faint"],
            )
        )
        return lines

    metrics = entry.get("metrics") or {}
    solved = _integer(metrics.get("solved"))
    easy = _integer(metrics.get("easy"))
    medium = _integer(metrics.get("medium"))
    hard = _integer(metrics.get("hard"))

    if solved is not None:
        lines.append(_text(left, y + 142, "{:,}".format(solved), size=44, weight=700))
        lines.append(
            _text(left, y + 164, "PROBLEMS SOLVED", size=9.5, fill=COLORS["muted"], letter_spacing=1.4)
        )
    else:
        lines.append(_text(left, y + 142, "n/a", size=44, weight=700, fill=COLORS["faint"]))
        lines.append(
            _text(left, y + 164, "PROBLEMS SOLVED - UNAVAILABLE", size=9.5, fill=COLORS["faint"], letter_spacing=1.0)
        )

    total = solved if solved and solved > 0 else None
    for index, (label, count, color) in enumerate(
        (("Easy", easy, EASY), ("Medium", medium, MEDIUM), ("Hard", hard, HARD))
    ):
        row = y + 192 + index * 26
        lines.append(_text(left, row, label, size=11, fill=color, weight=600))
        lines.append(
            _text(
                right,
                row,
                "{:,}".format(count) if count is not None else "n/a",
                size=11,
                weight=600,
                anchor="end",
            )
        )
        bar_x = left + 64
        bar_width = right - left - 64 - 52
        lines.append(_rect(bar_x, row - 8, bar_width, 6, "#103657", rx=3))
        if total and count is not None:
            filled = round(bar_width * min(count, total) / total, 1)
            if filled > 0:
                lines.append(_rect(bar_x, row - 8, filled, 6, color, rx=3, opacity=0.92))

    rank = _display(metrics.get("global_rank"), minimum=0)
    acceptance = _display(metrics.get("acceptance_rate"), minimum=0, maximum=100, decimals=1)
    streak = _integer(metrics.get("streak_days"))
    active_days = _integer(metrics.get("total_active_days"))

    tiles = (
        ("Global rank", "#%s" % rank if rank else "n/a", _icon_bars(left + 14, y + 288, COLORS["ocean"])),
        ("Acceptance", "%s%%" % acceptance if acceptance else "n/a", _icon_target(left + 271, y + 288, COLORS["turquoise"])),
        ("Current streak", "%s days" % streak if streak is not None else "n/a", _icon_flame(left + 14, y + 344, COLORS["amber"])),
        ("Active days", "%s" % active_days if active_days is not None else "n/a", _icon_calendar(left + 271, y + 344, COLORS["ocean"])),
    )
    for index, (label, value, icon) in enumerate(tiles):
        tile_x = left + (index % 2) * 257
        tile_y = y + 270 + (index // 2) * 56
        lines.extend(_metric_tile(tile_x, tile_y, 247, 48, label, value, icon))

    lines.append(
        _text(left, y + 400, "LANGUAGES", size=9, fill=COLORS["muted"], letter_spacing=1.4)
    )
    languages = metrics.get("languages")
    items: List[Tuple[str, int]] = []
    if isinstance(languages, dict):
        for name, count in languages.items():
            parsed = _integer(count)
            if parsed is not None:
                items.append((str(name), parsed))
    items.sort(key=lambda item: (-item[1], item[0]))
    items = items[:4]

    if not items:
        lines.append(_text(left, y + 422, "unavailable", size=10, fill=COLORS["faint"]))
    else:
        max_count = max(count for _, count in items) or 1
        for index, (name, count) in enumerate(items):
            row = y + 422 + index * 19
            lines.append(_text(left, row, name, size=10.5, fill=COLORS["text"]))
            lines.append(
                _text(right, row, "{:,}".format(count), size=10.5, anchor="end", fill=COLORS["muted"])
            )
            bar_x = left + 100
            bar_width = right - left - 100 - 40
            lines.append(_rect(bar_x, row - 7, bar_width, 4, "#103657", rx=2))
            filled = round(bar_width * count / max_count, 1)
            if filled > 0:
                color = COLORS["turquoise"] if index == 0 else COLORS["deep"]
                lines.append(_rect(bar_x, row - 7, filled, 4, color, rx=2))

    badge = metrics.get("active_badge")
    badge_text = str(badge) if badge else "none"
    lines.append(_star(left + 5, y + 501, 0.8, COLORS["gold"]))
    lines.append(_text(left + 16, y + 505, badge_text, size=10.5, fill=COLORS["turquoise"] if badge else COLORS["faint"]))
    lines.append(
        _text(right, y + 505, "ACTIVE BADGE", size=8.5, fill=COLORS["muted"], anchor="end", letter_spacing=0.8)
    )
    return lines


def _skill_entry(badges: Dict[str, Any], name: str) -> Optional[Dict[str, Any]]:
    wanted = name.strip().lower()
    for key, value in badges.items():
        if str(key).strip().lower() == wanted and isinstance(value, dict):
            return value
    return None


def _hackerrank_panel(entry: Optional[Dict[str, Any]], x: float, y: float, width: float, height: float) -> List[str]:
    lines = [_card(x, y, width, height)]
    lines.extend(_platform_header(entry, x, y, width, "HackerRank"))
    left = x + 24
    right = x + width - 24

    if not _platform_has_data(entry):
        lines.append(
            _text(
                left,
                y + 150,
                "No HackerRank statistics available for this run.",
                size=13,
                fill=COLORS["muted"],
            )
        )
        lines.append(
            _text(
                left,
                y + 172,
                "Metrics are shown only when the generated data provides them.",
                size=10,
                fill=COLORS["faint"],
            )
        )
        return lines

    metrics = entry.get("metrics") or {}
    challenges = _integer(metrics.get("total_challenges_solved"))
    total_stars = _integer(metrics.get("total_stars"))

    if challenges is not None:
        lines.append(_text(left, y + 142, "{:,}".format(challenges), size=44, weight=700))
        lines.append(
            _text(left, y + 164, "CHALLENGES SOLVED", size=9.5, fill=COLORS["muted"], letter_spacing=1.4)
        )
    else:
        lines.append(_text(left, y + 142, "n/a", size=44, weight=700, fill=COLORS["faint"]))
        lines.append(
            _text(left, y + 164, "CHALLENGES SOLVED - UNAVAILABLE", size=9.5, fill=COLORS["faint"], letter_spacing=1.0)
        )

    if total_stars is not None:
        lines.append(_text(right, y + 142, "{:,}".format(total_stars), size=30, weight=700, anchor="end", fill=COLORS["gold"]))
        lines.append(
            _text(right, y + 164, "TOTAL STARS", size=9, fill=COLORS["muted"], anchor="end", letter_spacing=1.4)
        )
    else:
        lines.append(_text(right, y + 142, "n/a", size=30, weight=700, anchor="end", fill=COLORS["faint"]))
        lines.append(
            _text(right, y + 164, "TOTAL STARS - UNAVAILABLE", size=9, fill=COLORS["faint"], anchor="end", letter_spacing=1.0)
        )

    lines.append(
        _text(left, y + 194, "SKILL TRACKS", size=9, fill=COLORS["muted"], letter_spacing=1.4)
    )

    badges = metrics.get("skill_badges")
    badges = badges if isinstance(badges, dict) else {}
    skills = (
        ("Problem Solving", "problem_solving_stars"),
        ("C++", "cpp_stars"),
        ("Java", "java_stars"),
        ("Python", "python_stars"),
        ("SQL", "sql_stars"),
    )
    for index, (name, fallback_key) in enumerate(skills):
        top = y + 206 + index * 46
        data = _skill_entry(badges, name) or {}
        star_count = _integer(data.get("stars"), minimum=0)
        if star_count is None:
            star_count = _integer(metrics.get(fallback_key), minimum=0)
        if star_count is not None and star_count > 6:
            star_count = None
        solved = _integer(data.get("solved"))
        points = _display(data.get("points"), minimum=0)
        rank = _display(data.get("rank"), minimum=0)

        lines.append(
            _rect(left, top, 504, 40, COLORS["tile"], rx=8, stroke=COLORS["tile_border"], stroke_width=1)
        )
        lines.append(_text(left + 12, top + 16, name, size=11.5, weight=600))

        if star_count is None:
            lines.append(_text(left + 150, top + 16, "unrated", size=10, fill=COLORS["faint"]))
        elif star_count == 0:
            lines.append(_text(left + 150, top + 16, "no stars", size=10, fill=COLORS["faint"]))
        else:
            lines.extend(_stars(left + 150, top + 13, star_count))

        lines.append(
            _text(
                right - 12,
                top + 16,
                "%s solved" % "{:,}".format(solved) if solved is not None else "solved n/a",
                size=10.5,
                anchor="end",
                fill=COLORS["muted"],
            )
        )

        details = []
        if points is not None:
            details.append("%s pts" % points)
        if rank is not None:
            details.append("rank #%s" % rank)
        lines.append(
            _text(
                left + 12,
                top + 31,
                " · ".join(details) if details else "points/rank unavailable",
                size=9,
                fill=COLORS["faint"],
            )
        )

    verified = metrics.get("verified_skills")
    if isinstance(verified, list) and verified:
        shown = [str(item) for item in verified[:3]]
        suffix = " +%d" % (len(verified) - len(shown)) if len(verified) > len(shown) else ""
        lines.append(
            _text(
                left,
                y + 458,
                "VERIFIED SKILLS",
                size=8.5,
                fill=COLORS["muted"],
                letter_spacing=0.8,
            )
        )
        lines.append(
            _text(left + 110, y + 458, ", ".join(shown) + suffix, size=9.5, fill=COLORS["text"])
        )

    member_bits = []
    if metrics.get("member_since"):
        member_bits.append("member since %s" % metrics["member_since"])
    if metrics.get("country"):
        member_bits.append(str(metrics["country"]))
    if metrics.get("level") is not None:
        member_bits.append("level %s" % metrics["level"])
    if member_bits:
        lines.append(
            _text(left, y + 480, " · ".join(member_bits), size=9, fill=COLORS["faint"])
        )

    return lines


def _definitions() -> str:
    return """<defs>
  <linearGradient id="cp-bg" x1="0" y1="0" x2="1" y2="1">
    <stop offset="0" stop-color="%s"/>
    <stop offset="1" stop-color="%s"/>
  </linearGradient>
  <radialGradient id="cp-glow-a" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="%s" stop-opacity="0.30"/>
    <stop offset="1" stop-color="%s" stop-opacity="0"/>
  </radialGradient>
  <radialGradient id="cp-glow-b" cx="0.5" cy="0.5" r="0.5">
    <stop offset="0" stop-color="%s" stop-opacity="0.24"/>
    <stop offset="1" stop-color="%s" stop-opacity="0"/>
  </radialGradient>
  <linearGradient id="cp-accent" x1="0" y1="0" x2="1" y2="0">
    <stop offset="0" stop-color="%s"/>
    <stop offset="1" stop-color="%s"/>
  </linearGradient>
  <pattern id="cp-dots" width="26" height="26" patternUnits="userSpaceOnUse">
    <circle cx="2" cy="2" r="1" fill="%s" opacity="0.35"/>
  </pattern>
</defs>""" % (
        COLORS["background_top"],
        COLORS["background_bottom"],
        COLORS["turquoise"],
        COLORS["background_top"],
        COLORS["ocean"],
        COLORS["background_bottom"],
        COLORS["turquoise"],
        COLORS["ocean"],
        COLORS["deep"],
    )


def generate_profile_svg(data: Sequence[Any]) -> str:
    """
    Build the deterministic dashboard SVG from external-statistics entries.

    Platform solved counts are never summed. Missing values render as explicit
    unavailable indicators.
    """
    if not isinstance(data, (list, tuple)):
        raise ProfileSvgError("External statistics data must be a list")

    leetcode = _find_platform(data, "LeetCode")
    hackerrank = _find_platform(data, "HackerRank")

    parts = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        '<svg xmlns="%s" viewBox="%s" width="%d" height="%d" role="img" aria-labelledby="cp-title cp-desc">'
        % (SVG_NS, VIEWBOX, WIDTH, HEIGHT),
        "<title id=\"cp-title\">Pratham Kashyap - coding profile dashboard</title>",
        "<desc id=\"cp-desc\">LeetCode and HackerRank statistics with per-platform retrieval status, source type and last retrieved timestamp. Counts are never combined across platforms.</desc>",
        _definitions(),
        _rect(0, 0, WIDTH, HEIGHT, "url(#cp-bg)", rx=24),
        _rect(0, 0, WIDTH, HEIGHT, "url(#cp-dots)", rx=24, opacity=0.45),
        _circle(170, 80, 230, "url(#cp-glow-a)"),
        _circle(1040, 610, 270, "url(#cp-glow-b)"),
    ]

    parts.append(
        _text(32, 40, "COMPETITIVE PROGRAMMING · PROFILE DASHBOARD", size=10, fill=COLORS["turquoise"], weight=700, letter_spacing=2.0)
    )
    parts.append(_text(32, 72, "Pratham Kashyap", size=28, weight=700))
    parts.append(
        _text(1168, 40, "prathamkashyap/competitive-programming", size=10, fill=COLORS["faint"], anchor="end", family=MONO_FONT)
    )
    parts.append(
        _text(1168, 58, "generated from external-stats.json", size=10, fill=COLORS["faint"], anchor="end", family=MONO_FONT)
    )
    parts.append(_line(32, 84, 1168, 84, COLORS["card_border"], 1, 0.6))

    parts.extend(_leetcode_panel(leetcode, 32, 96, 552, 520))
    parts.extend(_hackerrank_panel(hackerrank, 616, 96, 552, 520))

    parts.append(
        _text(32, 650, "prathamkashyap/competitive-programming", size=9.5, fill=COLORS["faint"], family=MONO_FONT)
    )
    parts.append(
        _text(1168, 650, "Per-platform counts are never combined into a unique total.", size=9.5, fill=COLORS["faint"], anchor="end")
    )
    parts.append("</svg>")

    return "\n".join(parts) + "\n"


def validate_profile_svg(svg_text: str) -> bool:
    """
    Validate SVG structure and self-containment.

    Checks well-formed XML, the SVG namespace, a viewBox, no scripts, no
    foreign objects, no raster images, no event handlers, and no external
    resource references (hyperlinks on <a> are allowed).
    """
    if not isinstance(svg_text, str) or not svg_text.strip():
        raise SvgValidationError("SVG output is empty")

    try:
        root = ElementTree.fromstring(svg_text)
    except ElementTree.ParseError as error:
        raise SvgValidationError("SVG is not well-formed XML: %s" % error) from None

    if root.tag != "{%s}svg" % SVG_NS:
        raise SvgValidationError("SVG root element or namespace is missing")
    if not root.attrib.get("viewBox"):
        raise SvgValidationError("SVG viewBox is missing")

    for element in root.iter():
        tag = element.tag.rsplit("}", 1)[-1]
        if tag in ("script", "foreignObject", "image"):
            raise SvgValidationError("SVG contains unsupported element: %s" % tag)
        for attribute in element.attrib:
            local = attribute.rsplit("}", 1)[-1]
            if local.lower().startswith("on"):
                raise SvgValidationError("SVG contains an event handler attribute")
            if local == "href":
                value = element.attrib[attribute]
                if tag != "a" and (value.startswith("http") or value.startswith("//")):
                    raise SvgValidationError("SVG contains an external resource reference")
        if tag == "style" and "url(http" in (element.text or ""):
            raise SvgValidationError("SVG style references an external resource")

    return True


def validate_profile_svg_file(path: Path) -> bool:
    """Validate an SVG file on disk."""
    return validate_profile_svg(Path(path).read_text(encoding="utf-8"))


def write_profile_svg(input_path: Path, output_path: Path) -> Path:
    """
    Read the generated JSON contract, render, validate, and atomically write.

    Raises ProfileSvgError when the input is invalid or the SVG fails
    validation. The previous output is never replaced by an invalid document.
    """
    input_path = Path(input_path)
    output_path = Path(output_path)

    try:
        data = json.loads(input_path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as error:
        raise ProfileSvgError(
            "Cannot read external statistics JSON: %s" % type(error).__name__
        ) from None

    if not isinstance(data, list):
        raise ProfileSvgError("External statistics JSON must be a list")

    svg = generate_profile_svg(data)
    validate_profile_svg(svg)

    output_path.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary = tempfile.mkstemp(
        prefix=".coding-profile-", suffix=".svg", dir=str(output_path.parent)
    )
    try:
        with os.fdopen(descriptor, "w", encoding="utf-8") as handle:
            handle.write(svg)
            handle.flush()
            os.fsync(handle.fileno())
        os.replace(temporary, output_path)
        os.chmod(output_path, 0o644)
    except Exception:
        try:
            os.unlink(temporary)
        except OSError:
            pass
        raise

    return output_path


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="python3 -m scripts.external_stats.profile_svg",
        description=(
            "Generate the deterministic LeetCode/HackerRank SVG dashboard from "
            "the external statistics JSON contract."
        ),
    )
    parser.add_argument(
        "--input",
        type=Path,
        default=Path("docs/generated/external-stats.json"),
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("docs/generated/coding-profile.svg"),
    )
    parser.add_argument(
        "--validate",
        type=Path,
        help="Validate an existing SVG file and exit.",
    )
    return parser


def main(argv=None) -> int:
    args = build_parser().parse_args(argv)
    try:
        if args.validate:
            validate_profile_svg_file(args.validate)
            print("SVG valid: %s" % args.validate)
            return 0
        output = write_profile_svg(args.input, args.output)
    except (ProfileSvgError, OSError) as error:
        print("Error: %s" % error, file=sys.stderr)
        return 1
    print("Generated: %s" % output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
