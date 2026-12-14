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

from .badge_assets import CODECHEF_BADGE_IMAGES, CODECHEF_DAILY_STREAK_GEM, LEETCODE_BADGE_IMAGES
from .extra_renderers import render_codechef_card, render_geeksforgeeks_card
from .hackerrank_skill_icons import SKILL_ICONS
from .mastery_renderer import render_mastery_card
from .platform_art import CODECHEF_DIAMOND
from .platform_logos import LOGO_COLORS, LOGO_PATHS, LOGO_VIEWBOX

SVG_NS = "http://www.w3.org/2000/svg"
XLINK_NS = "http://www.w3.org/1999/xlink"

IVORY = "#F5F2EC"
MUTED = "#8A8A90"
MONO = "ui-monospace, 'SFMono-Regular', Menlo, Consolas, monospace"
SANS = "'Segoe UI', 'Helvetica Neue', Arial, sans-serif"

TIER_COLORS = {
    "advanced": "#F472B6",
    "intermediate": "#A78BFA",
    "fundamental": "#22D3EE",
}
TIER_ALT_COLORS = {
    "advanced": "#F68DC5",
    "intermediate": "#B79DFB",
    "fundamental": "#4CE0F5",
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
    width_attr: Optional[str] = None, height_attr: Optional[str] = None,
    font_family: Optional[str] = None, xmlns_xlink: bool = False,
) -> str:
    extra_ns = (' xmlns:xlink="%s"' % XLINK_NS) if xmlns_xlink else ""
    w_val = width_attr if width_attr is not None else str(width)
    size_attrs = 'width=%s' % quoteattr(w_val)
    if height_attr is not None:
        if height_attr:
            size_attrs += ' height=%s' % quoteattr(height_attr)
    elif width_attr is None:
        size_attrs += ' height=%s' % quoteattr(str(height))
    font_attr = (' font-family=%s' % quoteattr(font_family)) if font_family else ""
    return (
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<svg xmlns="%s"%s viewBox="0 0 %d %d" %s role="img" aria-labelledby="t d"%s>\n'
        "<title id=\"t\">%s</title>\n<desc id=\"d\">%s</desc>\n%s\n%s\n</svg>\n"
        % (
            SVG_NS, extra_ns, width, height, size_attrs, font_attr,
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


def _arc_stroke_path(cx: float, cy: float, r: float, start_deg: float, end_deg: float) -> str:
    a0 = math.radians(start_deg)
    a1 = math.radians(end_deg)
    x0, y0 = cx + r * math.cos(a0), cy + r * math.sin(a0)
    x1, y1 = cx + r * math.cos(a1), cy + r * math.sin(a1)
    large = 1 if (end_deg - start_deg) > 180.0 else 0
    return "M%.2f %.2fA%s %s 0 %d 1 %.2f %.2f" % (x0, y0, _n(r), _n(r), large, x1, y1)


def _render_leetcode(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    W, H = 720, 420
    BG, PANEL, CARD_IN = "#1A1A1A", "#282828", "#333333"
    ORANGE, CREAM, MUTED_LC, DIM = "#FFA116", "#EFF1F6", "#9E9E9E", "#3E3E3E"
    FONT = "'Inter','Segoe UI',system-ui,-apple-system,Helvetica,Arial,sans-serif"
    username = (entry or {}).get("username") or "prathamkashyap"

    body = [
        '<rect width="720" height="420" rx="16" fill="%s"/>' % BG,
        '<rect x=".5" y=".5" width="719" height="419" rx="16" fill="none" stroke="#2E2E2E"/>',
        _logo("leetcode", 36, 30, 26.88, ORANGE),
        '<text x="72" y="48" font-size="20" font-weight="700" fill="%s">LeetCode</text>' % CREAM,
        '<text x="72" y="64" font-size="9.5" fill="%s" font-family="ui-monospace,\'SFMono-Regular\',Menlo,Consolas,monospace">@%s</text>' % (MUTED_LC, escape(str(username))),
    ]

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "LeetCode", 36, 200)
        return W, H, _doc(W, H, "LeetCode profile figure", "LeetCode statistics unavailable.", body, font_family=FONT)

    solved = _integer(metrics.get("solved"))
    easy = _integer(metrics.get("easy"))
    medium = _integer(metrics.get("medium"))
    hard = _integer(metrics.get("hard"))
    rank = _display_int(metrics.get("global_rank"))
    acceptance = _display(metrics.get("acceptance_rate"), 0, 100, 1)
    streak = _integer(metrics.get("streak_days"))
    active_days = _integer(metrics.get("total_active_days"))
    badges = _integer(metrics.get("badges_count"))

    rank_label = ("Rank %s" % rank) if rank else "Rank n/a"
    pill_w = round(max(84.0, len(rank_label) * 5.6 + 37.6), 1)
    pill_x = round(684.0 - pill_w, 1)
    body.append('<rect x="%.1f" y="36" width="%.1f" height="22" rx="11" fill="%s" stroke="#3E3E3E"/>' % (pill_x, pill_w, PANEL))
    body.append('<circle cx="%.1f" cy="47" r="3" fill="%s"/>' % (pill_x + 13.0, ORANGE))
    body.append('<text x="%.1f" y="50.5" font-size="9.5" font-weight="600" fill="%s">%s</text>' % (pill_x + 22.0, CREAM, escape(rank_label)))

    # Left card: Solved Problems
    body.append('<rect x="36" y="88" width="300" height="262" rx="12" fill="%s"/>' % PANEL)
    body.append('<text x="56" y="114" font-size="10" font-weight="600" fill="%s">Solved Problems</text>' % MUTED_LC)
    body.append('<path d="M80.99 245.01A58 58 0 1 1 163.01 245.01" fill="none" stroke="#333333" stroke-width="6" stroke-linecap="round" opacity="1"/>')

    diff_rows = (
        ("Easy", easy, "#3AADA5"),
        ("Medium", medium, "#E3A833"),
        ("Hard", hard, "#DB5A5F"),
    )
    nonzero_diffs = [(lbl, val, col) for lbl, val, col in diff_rows if val is not None and val > 0]
    diff_sum = sum(val for _, val, _ in nonzero_diffs)
    if diff_sum > 0:
        gap_deg = 3.5
        avail_deg = 266.0 - gap_deg * max(0, len(nonzero_diffs) - 1)
        cur_deg = 137.0
        for _, val, col in nonzero_diffs:
            sweep = avail_deg * val / diff_sum
            d = _arc_stroke_path(122.0, 202.0, 58.0, cur_deg, cur_deg + sweep)
            body.append('<path d="%s" fill="none" stroke="%s" stroke-width="6" stroke-linecap="round" opacity="0.85"/>' % (d, col))
            cur_deg += sweep + gap_deg

    body.append('<text x="122" y="208" font-size="30" font-weight="700" fill="%s" text-anchor="middle">%s</text>' % (
        CREAM, "{:,}".format(solved) if solved is not None else "n/a",
    ))
    body.append('<text x="122" y="224" font-size="9" fill="%s" text-anchor="middle">Solved</text>' % MUTED_LC)

    valid_diffs = [val for _, val, _ in diff_rows if val is not None]
    max_diff = max(valid_diffs) if valid_diffs else 0
    for idx, (label, val, col) in enumerate(diff_rows):
        cy = 136 + idx * 48
        bar_w = (90.0 * val / max_diff) if (val is not None and max_diff > 0) else 0.0
        body.append('<rect x="206" y="%d" width="110" height="40" rx="8" fill="%s"/>' % (cy, CARD_IN))
        body.append('<text x="216" y="%d" font-size="9" font-weight="600" fill="%s">%s</text>' % (cy + 16, col, label))
        body.append('<text x="306" y="%d" font-size="11" font-weight="700" fill="%s" text-anchor="end">%s</text>' % (
            cy + 16, CREAM, "{:,}".format(val) if val is not None else "n/a",
        ))
        body.append('<rect x="216" y="%d" width="90" height="4" rx="2" fill="#262626"/><rect x="216" y="%d" width="%.1f" height="4" rx="2" fill="%s" opacity=".8"/>' % (
            cy + 25, cy + 25, bar_w, col,
        ))

    languages = metrics.get("languages")
    items: List[Tuple[str, int]] = []
    if isinstance(languages, dict):
        for name, count in languages.items():
            parsed = _integer(count)
            if parsed is not None:
                items.append((str(name), parsed))
    items.sort(key=lambda item: (-item[1], item[0]))

    body.append('<line x1="56" y1="288" x2="316" y2="288" stroke="%s"/>' % DIM)
    body.append('<text x="56" y="306" font-size="9" font-weight="600" fill="%s">Languages</text>' % MUTED_LC)
    if items:
        lx = 56.0
        for name, count in items[:4]:
            txt = "%s ×%s" % (name, "{:,}".format(count))
            pw = round(len(txt) * 5.2 + 11.6, 1)
            if lx + pw > 328.0:
                break
            body.append('<rect x="%.1f" y="314" width="%.1f" height="20" rx="10" fill="%s"/>' % (lx, pw, CARD_IN))
            body.append('<text x="%.1f" y="327.5" font-size="8.8" fill="%s">%s <tspan fill="%s">×%s</tspan></text>' % (
                lx + 10.0, CREAM, escape(name), MUTED_LC, "{:,}".format(count),
            ))
            lx += pw + 6.0
    else:
        body.append('<text x="56" y="327.5" font-size="8.8" fill="%s">language distribution unavailable</text>' % MUTED_LC)

    # Right card: Badges
    body.append('<rect x="348" y="88" width="336" height="262" rx="12" fill="%s"/>' % PANEL)
    body.append('<text x="368" y="114" font-size="10" font-weight="600" fill="%s">Badges</text>' % MUTED_LC)
    body.append('<text x="664" y="115" font-size="9" fill="%s" text-anchor="end"><tspan font-size="14" font-weight="700" fill="%s">%s</tspan>  earned</text>' % (
        MUTED_LC, CREAM, str(badges) if badges is not None else "n/a",
    ))

    top_badges = (
        ("100_days_2026", "100 Days", "2026"),
        ("50_days_2026", "50 Days", "2026"),
        ("leetcode_75", "LeetCode 75", "Study plan"),
        ("top_interview_150", "Top Interview", "150"),
    )
    for idx, (key, title_txt, sub_txt) in enumerate(top_badges):
        bx = 373.0 + idx * 74.0
        cx = 405 + idx * 74
        uri = LEETCODE_BADGE_IMAGES.get(key, "")
        if uri:
            body.append('<image x="%.1f" y="126.0" width="64" height="64" href="%s"/>' % (bx, uri))
        body.append('<text x="%d" y="205" font-size="8.6" font-weight="600" fill="%s" text-anchor="middle">%s</text>' % (cx, CREAM, title_txt))
        body.append('<text x="%d" y="216" font-size="7.6" fill="#6B6B6B" text-anchor="middle">%s</text>' % (cx, sub_txt))

    body.append('<line x1="368" y1="230" x2="664" y2="230" stroke="%s"/>' % DIM)
    body.append('<text x="368" y="248" font-size="9" font-weight="600" fill="%s">Monthly Daily Challenge</text>' % MUTED_LC)
    body.append('<text x="664" y="248" font-size="8.5" fill="#6B6B6B" text-anchor="end">Jul – Nov 2026</text>')
    monthly_badges = (("jul", "Jul"), ("aug", "Aug"), ("sep", "Sep"), ("oct", "Oct"), ("nov", "Nov"))
    for idx, (key, label) in enumerate(monthly_badges):
        bx = 373.6 + idx * 59.2
        cx = bx + 24.0
        uri = LEETCODE_BADGE_IMAGES.get(key, "")
        if uri:
            body.append('<image x="%.1f" y="260.0" width="48" height="48" href="%s"/>' % (bx, uri))
        body.append('<text x="%.1f" y="324" font-size="8.5" font-weight="600" fill="%s" text-anchor="middle">%s</text>' % (cx, MUTED_LC, label))

    # Bottom 4 stat cards
    bottom_cards = (
        ("Acceptance", ("%s%%" % acceptance) if acceptance else "n/a", ORANGE),
        ("Streak", ("%d days" % streak) if streak is not None else "n/a", CREAM),
        ("Active Days", ("{:,}".format(active_days)) if active_days is not None else "n/a", CREAM),
        ("Badges", str(badges) if badges is not None else "n/a", CREAM),
    )
    for idx, (label, val, col) in enumerate(bottom_cards):
        cx = 36.0 + idx * 164.5
        body.append('<rect x="%.1f" y="360" width="154.5" height="40" rx="10" fill="%s"/>' % (cx, PANEL))
        body.append('<text x="%.1f" y="376" font-size="8" fill="%s">%s</text>' % (cx + 14.0, MUTED_LC, label))
        body.append('<text x="%.1f" y="391" font-size="12.5" font-weight="700" fill="%s">%s</text>' % (cx + 14.0, col, escape(val)))

    desc = (
        "LeetCode: %s problems solved (%s easy, %s medium, %s hard), %s acceptance, rank %s, %s badges."
        % (
            "{:,}".format(solved) if solved is not None else "n/a",
            easy if easy is not None else "n/a",
            medium if medium is not None else "n/a",
            hard if hard is not None else "n/a",
            ("%s%%" % acceptance) if acceptance else "n/a",
            rank or "n/a",
            badges if badges is not None else "n/a",
        )
    )
    return W, H, _doc(W, H, "LeetCode profile figure", desc, body, font_family=FONT)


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
    BG, PANEL, HDR = "#0F1A26", "#15222F", "#1A2B3B"
    LINE, IVORY_CF, MUTED_CF, DIM_CF = "#26374A", "#ECEFF3", "#8FA1B3", "#5D7084"
    FONT = "Verdana,'DejaVu Sans','Segoe UI',Tahoma,sans-serif"
    username = str((entry or {}).get("username") or "prathamkashyap")
    profile_url = (entry or {}).get("profile_url")

    defs = """<defs>
<linearGradient id="metal" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#F2F4F7"/><stop offset=".45" stop-color="#B9BEC5"/><stop offset=".55" stop-color="#9CA2AA"/><stop offset="1" stop-color="#D7DBE0"/></linearGradient>
<linearGradient id="metalD" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#6E747C"/><stop offset="1" stop-color="#3E434A"/></linearGradient>
<radialGradient id="face" cx=".5" cy=".38" r=".7"><stop offset="0" stop-color="#22303F"/><stop offset="1" stop-color="#0D1620"/></radialGradient>
<radialGradient id="halo" cx=".5" cy=".5" r=".5"><stop offset="0" stop-color="#9FB4CC" stop-opacity=".18"/><stop offset="1" stop-color="#9FB4CC" stop-opacity="0"/></radialGradient>
<linearGradient id="rib" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#8A9097"/><stop offset="1" stop-color="#5F656C"/></linearGradient>
<path id="ringtxt" d="M289.57 237.97 A72 72 0 1 1 430.43 237.97"/>
</defs>"""

    body = [
        '<rect width="720" height="420" rx="16" fill="%s"/>' % BG,
        '<clipPath id="card"><rect width="720" height="420" rx="16"/></clipPath><g clip-path="url(#card)"><rect x="0" y="0" width="240" height="4" fill="#F5C33B"/><rect x="240" y="0" width="240" height="4" fill="#1F8ACB"/><rect x="480" y="0" width="240" height="4" fill="#C1272D"/></g>',
        '<rect x=".5" y=".5" width="719" height="419" rx="16" fill="none" stroke="%s"/>' % LINE,
        '<rect x="40.00" y="34.25" width="6.60" height="14.85" rx="1.65" fill="#F5C33B"/><rect x="49.90" y="29.30" width="6.60" height="19.80" rx="1.65" fill="#1F8ACB"/><rect x="59.80" y="37.55" width="6.60" height="11.55" rx="1.65" fill="#C1272D"/>',
        '<text x="74" y="48" font-size="18" font-weight="700" fill="%s" letter-spacing="-.3">Codeforces</text>' % IVORY_CF,
    ]

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _identity(entry, 40, 74)
        body += _unavailable(entry, "Codeforces", 40, 190)
        return W, H, _doc(W, H, "Codeforces profile figure", "Codeforces statistics unavailable.", body, defs, font_family=FONT, xmlns_xlink=True)

    rating_num = _integer(metrics.get("rating"))
    rating = _display_int(metrics.get("rating"))
    max_rating_num = _integer(metrics.get("max_rating"))
    max_rating = _display_int(metrics.get("max_rating"))
    rank = metrics.get("rank")
    max_rank = metrics.get("max_rank")
    solved = _display_int(metrics.get("solved"))
    rank_lower = str(rank or "").strip().lower()
    rank_title = str(rank).title() if rank else "Unrated"
    rank_upper = str(rank).upper() if rank else "UNRATED"

    display_colors = {
        "unrated": "#A0A0A0",
        "newbie": "#A0A0A0",
        "pupil": "#2E9E2E",
        "specialist": "#03A89E",
        "expert": "#3B5BFF",
        "candidate master": "#AA00AA",
        "master": "#FF8C00",
        "international master": "#FF8C00",
        "grandmaster": "#FF3333",
        "international grandmaster": "#FF0000",
        "legendary grandmaster": "#FF0000",
    }
    rank_color = display_colors.get(rank_lower, "#A0A0A0")
    max_rank_color = display_colors.get(str(max_rank or "").strip().lower(), "#A0A0A0")

    if isinstance(profile_url, str) and profile_url:
        body.append('<text x="40" y="74" font-size="10" fill="%s">%s <tspan font-weight="700" fill="%s"><a href=%s>%s</a></tspan></text>' % (
            MUTED_CF, escape(rank_title), rank_color, quoteattr(profile_url), escape(username),
        ))
    else:
        body.append('<text x="40" y="74" font-size="10" fill="%s">%s <tspan font-weight="700" fill="%s">%s</tspan></text>' % (
            MUTED_CF, escape(rank_title), rank_color, escape(username),
        ))
    body.append('<text x="680" y="44" font-size="8.5" fill="%s" text-anchor="end" letter-spacing="1">PROFILE</text>' % DIM_CF)
    body.append('<text x="680" y="60" font-size="10" fill="%s" text-anchor="end">codeforces.com/profile/<tspan fill="%s">%s</tspan></text>' % (
        MUTED_CF, IVORY_CF, escape(username),
    ))

    # Left Rating card
    body.append('<rect x="36" y="96" width="200" height="250" rx="8" fill="%s" stroke="%s"/>' % (PANEL, LINE))
    body.append('<path d="M36 104a8 8 0 0 1 8-8h184a8 8 0 0 1 8 8v16h-200z" fill="%s"/>' % HDR)
    body.append('<line x1="36" y1="120" x2="236" y2="120" stroke="%s"/>' % LINE)
    body.append('<text x="48" y="112" font-size="8.5" font-weight="700" fill="#1F8ACB" letter-spacing=".4">→ Rating</text>')
    body.append('<text x="52" y="178" font-size="56" font-weight="700" fill="%s" letter-spacing="-2">%s</text>' % (rank_color, rating or "n/a"))
    body.append('<text x="54" y="198" font-size="9.5" fill="%s">Contest rating</text>' % MUTED_CF)
    body.append('<text x="54" y="216" font-size="9.5" fill="%s">max. <tspan fill="%s" font-weight="700">%s, %s</tspan></text>' % (
        MUTED_CF, max_rank_color, escape(str(max_rank or "n/a").lower()), max_rating or "n/a",
    ))
    body.append('<line x1="52" y1="234" x2="220" y2="234" stroke="%s"/>' % LINE)
    body.append('<text x="52" y="276" font-size="34" font-weight="700" fill="%s" letter-spacing="-1">%s</text>' % (IVORY_CF, solved or "n/a"))
    body.append('<text x="54" y="294" font-size="9.5" fill="%s">Problems solved</text>' % MUTED_CF)
    body.append('<rect x="52" y="310" width="168" height="20" rx="4" fill="%s"/>' % HDR)
    if rating_num is not None and max_rating_num is not None:
        pill_txt = "current = max rating" if rating_num == max_rating_num else ("max rating: %s" % max_rating)
    else:
        pill_txt = "rating history"
    body.append('<text x="136" y="323.5" font-size="8.5" fill="%s" text-anchor="middle">%s</text>' % (MUTED_CF, escape(pill_txt)))

    # Center emblem
    cx, cy = 360.0, 223.0
    body.append('<circle cx="360" cy="223" r="130" fill="url(#halo)"/>')
    for i in range(48):
        ang = math.radians(i * 7.5)
        r_in = 100.0
        r_out = 112.0 if i % 4 == 0 else (108.0 if i % 2 == 0 else 106.0)
        body.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="%s" stroke-opacity=".35" stroke-width="1.2" stroke-linecap="round"/>' % (
            cx + r_in * math.cos(ang), cy + r_in * math.sin(ang),
            cx + r_out * math.cos(ang), cy + r_out * math.sin(ang),
            rank_color,
        ))
    oct_pts1 = " ".join("%.2f,%.2f" % (cx + 96.0 * math.cos(math.radians(22.5 + k * 45)), cy + 96.0 * math.sin(math.radians(22.5 + k * 45))) for k in range(8))
    oct_pts2 = " ".join("%.2f,%.2f" % (cx + 89.0 * math.cos(math.radians(22.5 + k * 45)), cy + 89.0 * math.sin(math.radians(22.5 + k * 45))) for k in range(8))
    body.append('<polygon points="%s" fill="url(#metal)"/>' % oct_pts1)
    body.append('<polygon points="%s" fill="url(#metalD)"/>' % oct_pts2)
    body.append('<circle cx="360" cy="223" r="84" fill="url(#face)" stroke="#C9CED4" stroke-width="1.5"/>')
    body.append('<circle cx="360" cy="223" r="62" fill="none" stroke="%s" stroke-opacity=".5" stroke-width=".8"/>' % rank_color)
    body.append('<text font-size="7.6" font-weight="700" fill="#C9CED4" ><textPath xlink:href="#ringtxt" href="#ringtxt" startOffset="50%%" text-anchor="middle" letter-spacing="2.6">✦ CODEFORCES · %s ✦</textPath></text>' % escape(username.upper()))
    body.append('<rect x="342.00" y="176.25" width="9.00" height="20.25" rx="2.25" fill="#F5C33B"/><rect x="355.50" y="169.50" width="9.00" height="27.00" rx="2.25" fill="#1F8ACB"/><rect x="369.00" y="180.75" width="9.00" height="15.75" rx="2.25" fill="#C1272D"/>')
    body.append('<text x="360" y="239" font-size="34" font-weight="700" fill="#F2F4F7" text-anchor="middle" letter-spacing="-1">%s</text>' % (rating or "n/a"))
    body.append('<text x="360" y="253" font-size="7" fill="%s" text-anchor="middle" letter-spacing="2">RATING</text>' % MUTED_CF)
    body.append('<path d="M282 285 h20 v-4 h116 v4 h20 l-10 11 l10 11 h-40 v-4 h-76 v4 h-40 l10 -11 z" fill="#4C5259"/>')
    body.append('<rect x="302" y="279" width="116" height="26" rx="3" fill="url(#rib)" stroke="#C9CED4" stroke-width="1"/>')
    body.append('<text x="360" y="296.5" font-size="12" font-weight="700" fill="#FFFFFF" text-anchor="middle" letter-spacing="3">%s</text>' % escape(rank_upper))

    # Right Rank ladder card
    body.append('<rect x="484" y="96" width="200" height="250" rx="8" fill="%s" stroke="%s"/>' % (PANEL, LINE))
    body.append('<path d="M484 104a8 8 0 0 1 8-8h184a8 8 0 0 1 8 8v16h-200z" fill="%s"/>' % HDR)
    body.append('<line x1="484" y1="120" x2="684" y2="120" stroke="%s"/>' % LINE)
    body.append('<text x="496" y="112" font-size="8.5" font-weight="700" fill="#1F8ACB" letter-spacing=".4">→ Rank ladder</text>')

    ladder = (
        ("Legendary GM", "3000+", "#FF0000", 3000, "legendary grandmaster"),
        ("Int. Grandmaster", "2600", "#FF0000", 2600, "international grandmaster"),
        ("Grandmaster", "2400", "#FF3333", 2400, "grandmaster"),
        ("Int. Master", "2300", "#FF8C00", 2300, "international master"),
        ("Master", "2100", "#FF8C00", 2100, "master"),
        ("Candidate Master", "1900", "#AA00AA", 1900, "candidate master"),
        ("Expert", "1600", "#3B5BFF", 1600, "expert"),
        ("Specialist", "1400", "#03A89E", 1400, "specialist"),
        ("Pupil", "1200", "#2E9E2E", 1200, "pupil"),
        ("Newbie", "0", "#808080", 0, "newbie"),
    )
    active_idx = len(ladder) - 1
    for idx, (_, _, _, _, slug) in enumerate(ladder):
        if slug == rank_lower:
            active_idx = idx
            break
    for idx, (label, thresh, col, _, slug) in enumerate(ladder):
        ry = 127.0 + idx * 18.5
        is_active = (idx == active_idx and rank_lower != "unrated")
        if is_active:
            body.append('<rect x="492" y="%.1f" width="184" height="17" rx="4" fill="#24384C" stroke="%s" stroke-opacity=".6"/>' % (ry - 4.0, rank_color))
            body.append('<rect x="500" y="%.1f" width="4" height="9" rx="1" fill="%s" opacity="1"/>' % (ry, col))
            body.append('<text x="512" y="%.1f" font-size="8.6" fill="%s" font-weight="700">%s</text>' % (ry + 7.0, IVORY_CF, label))
            body.append('<text x="668" y="%.1f" font-size="8.2" fill="%s" text-anchor="end">%s</text>' % (ry + 7.0, IVORY_CF, thresh))
        else:
            body.append('<rect x="500" y="%.1f" width="4" height="9" rx="1" fill="%s" opacity="0.7"/>' % (ry, col))
            body.append('<text x="512" y="%.1f" font-size="8.6" fill="%s" font-weight="400">%s</text>' % (ry + 7.0, MUTED_CF, label))
            body.append('<text x="668" y="%.1f" font-size="8.2" fill="%s" text-anchor="end">%s</text>' % (ry + 7.0, DIM_CF, thresh))

    body.append('<line x1="496" y1="313.0" x2="672" y2="313.0" stroke="%s"/>' % LINE)
    if active_idx > 0 and rating_num is not None:
        next_label, _, next_col, next_min, _ = ladder[active_idx - 1]
        cur_min = ladder[active_idx][3]
        pts_needed = max(0, next_min - rating_num)
        prog_w = max(0.0, min(168.0, 168.0 * (rating_num - cur_min) / max(1, next_min - cur_min)))
        body.append('<text x="500" y="329.0" font-size="8.5" fill="%s">Next: <tspan fill="%s" font-weight="700">%s</tspan> in <tspan fill="%s" font-weight="700">%s</tspan></text>' % (
            MUTED_CF, next_col, next_label, IVORY_CF, "{:,}".format(pts_needed),
        ))
        body.append('<rect x="500" y="337.0" width="168" height="5" rx="2.5" fill="#22323F"/><rect x="500" y="337.0" width="%.1f" height="5" rx="2.5" fill="%s"/>' % (prog_w, rank_color))
        body.append('<text x="668" y="329.0" font-size="7.5" fill="%s" text-anchor="end">%s / %s</text>' % (DIM_CF, rating, next_min))
    else:
        body.append('<text x="500" y="329.0" font-size="8.5" fill="%s">Top tier reached</text>' % MUTED_CF)
        body.append('<rect x="500" y="337.0" width="168" height="5" rx="2.5" fill="%s"/>' % rank_color)

    # Bottom rating scale
    scale_segs = (
        (36.0, 259.2, "#808080"),
        (295.2, 43.2, "#2E9E2E"),
        (338.4, 43.2, "#03A89E"),
        (381.6, 64.8, "#3B5BFF"),
        (446.4, 43.2, "#AA00AA"),
        (489.6, 64.8, "#FF8C00"),
        (554.4, 129.6, "#FF3333"),
    )
    for sx, sw, scol in scale_segs:
        body.append('<rect x="%.1f" y="372" width="%.1f" height="8" fill="%s" opacity=".55"/>' % (sx, sw, scol))
    body.append('<text x="36" y="362" font-size="8" font-weight="700" fill="%s" letter-spacing="1.2">RATING SCALE</text>' % DIM_CF)
    if rating_num is not None:
        mx = 36.0 + 648.0 * min(3000, max(0, rating_num)) / 3000.0
        body.append('<path d="M%.1f 368 l-5 -7 h10 z" fill="#F2F4F7"/>' % mx)
        body.append('<text x="%.1f" y="358" font-size="8" font-weight="700" fill="#F2F4F7" text-anchor="middle">%s</text>' % (mx, rating))
    for tx, anchor, lbl in ((36.0, "start", "0"), (295.2, "middle", "1200"), (381.6, "middle", "1600"), (446.4, "middle", "1900"), (554.4, "middle", "2400"), (684.0, "end", "3000")):
        body.append('<text x="%.1f" y="394" font-size="7" fill="%s" text-anchor="%s">%s</text>' % (tx, DIM_CF, anchor, lbl))

    desc = "Codeforces: rating %s (max %s), rank %s, %s problems solved." % (rating or "n/a", max_rating or "n/a", rank_title, solved or "n/a")
    return W, H, _doc(W, H, "Codeforces profile figure", desc, body, defs, font_family=FONT, xmlns_xlink=True)


# ---------------------------------------------------------------------------
# CodeChef - warm vertical menu card
# ---------------------------------------------------------------------------


def _render_codechef(entry: Optional[Dict[str, Any]]) -> Tuple[int, int, str]:
    return render_codechef_card(
        entry,
        {
            "metrics": _metrics,
            "has_data": _has_data,
            "display_int": _display_int,
            "integer": _integer,
            "logo": _logo,
            "unavailable": _unavailable,
            "doc": _doc,
        },
    )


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
    return render_geeksforgeeks_card(
        entry,
        {
            "metrics": _metrics,
            "has_data": _has_data,
            "display_int": _display_int,
            "integer": _integer,
            "logo": _logo,
            "unavailable": _unavailable,
            "doc": _doc,
        },
    )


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
    return render_mastery_card(
        entry,
        {
            "normalize_topics": _normalize_topics,
            "metrics": _metrics,
            "tier_summary": tier_summary,
            "top_topics": top_topics,
            "ring_arc_path": _ring_arc_path,
            "wrap_topic_name": _wrap_topic_name,
            "truncate": _truncate,
            "logo": _logo,
            "doc": _doc,
            "TIER_ORDER": TIER_ORDER,
            "TIER_COLORS": TIER_COLORS,
            "TIER_ALT_COLORS": TIER_ALT_COLORS,
        },
    )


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
        if tag in ("script", "foreignObject"):
            raise VisualValidationError("SVG contains unsupported element: %s" % tag)
        if tag == "image":
            href = None
            for attribute, value in element.attrib.items():
                if attribute.rsplit("}", 1)[-1] == "href":
                    href = value
                    break
            if not isinstance(href, str) or not href.startswith("data:image/"):
                raise VisualValidationError("SVG contains unsupported image reference")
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
