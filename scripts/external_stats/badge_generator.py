"""
Platform-native SVG badges with genuine brand logo paths.

Badges are generated from the external statistics pipeline. Each coding platform
gets one badge; the repository solutions badge is separate. Badge values are
never hardcoded in the README: they come from the generated statistics.
"""

from pathlib import Path
from typing import Any, Dict, Optional

from .platform_logos import LOGO_COLORS, LOGO_PATHS, LOGO_VIEWBOX

BADGE_HEIGHT = 30
BADGE_FONT = "ui-sans-serif, 'Segoe UI', 'Helvetica Neue', Arial, sans-serif"
BADGE_BACKGROUND = "#111113"
BADGE_TEXT = "#F5F2EC"

# Official dark brand colors are lightened where needed for contrast on the
# matte-black badge surface.
BADGE_ACCENTS = {
    "leetcode": "#FFA116",
    "codeforces": "#2B9FE0",
    "codechef": "#D08A4A",
    "hackerrank": "#00EA64",
    "hackerearth": "#7C8CF8",
    "geeksforgeeks": "#4CAF63",
}
REPO_ACCENT = "#D6B36A"


def _escape(value: Any) -> str:
    from xml.sax.saxutils import escape

    return escape(str(value))


def _logo(slug: str, x: float, y: float, size: float, color: str) -> str:
    path = LOGO_PATHS.get(slug)
    if not path:
        return ""
    scale = size / LOGO_VIEWBOX
    return (
        '<g transform="translate(%s %s) scale(%s)"><path d="%s" fill="%s"/></g>'
        % (_fmt(x), _fmt(y), _fmt(scale), path, color)
    )


def _fmt(value: float) -> str:
    number = float(value)
    return str(int(number)) if number.is_integer() else ("%.2f" % number).rstrip("0").rstrip(".")


def generate_svg_badge(
    label: str,
    value: str,
    color: str = "#FFA116",
    label_color: str = BADGE_TEXT,
    value_color: Optional[str] = None,
    width: Optional[int] = None,
    filename: Optional[Path] = None,
    logo: Optional[str] = None,
    logo_color: Optional[str] = None,
) -> str:
    """
    Generate one matte-black pill badge.

    ``logo`` selects one of the verified brand paths; the badge stays readable
    when no logo is available.
    """
    label = str(label)
    value = str(value)
    accent = color or "#FFA116"
    value_fill = value_color or accent
    logo_size = 14 if logo else 0
    left_pad = 10
    logo_space = 20 if logo else 0
    label_width = len(label) * 5.9
    value_width = len(value) * 6.7
    gap = 9
    right_pad = 12
    total = width or int(
        left_pad + logo_space + label_width + gap + value_width + right_pad
    )
    total = max(total, 96)

    logo_markup = ""
    if logo:
        logo_markup = _logo(
            logo,
            left_pad,
            (BADGE_HEIGHT - logo_size) / 2,
            logo_size,
            logo_color or LOGO_COLORS.get(logo, accent),
        )

    label_x = left_pad + logo_space
    svg = (
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" '
        'viewBox="0 0 %d %d" role="img" aria-label="%s: %s">'
        "<title>%s: %s</title>"
        "<rect x=\"0.5\" y=\"0.5\" width=\"%d\" height=\"%d\" rx=\"%d\" fill=\"%s\" "
        'stroke="%s" stroke-opacity="0.55"/>'
        "%s"
        '<text x="%s" y="19.5" font-family="%s" font-size="10" fill="%s">%s</text>'
        '<text x="%d" y="19.5" font-family="%s" font-size="10" font-weight="700" '
        'text-anchor="end" fill="%s">%s</text>'
        "</svg>"
        % (
            total, BADGE_HEIGHT, total, BADGE_HEIGHT,
            _escape(label), _escape(value), _escape(label), _escape(value),
            total - 1, BADGE_HEIGHT - 1, BADGE_HEIGHT // 2, BADGE_BACKGROUND, accent,
            logo_markup,
            _fmt(label_x), BADGE_FONT, label_color, _escape(label),
            total - right_pad, BADGE_FONT, value_fill, _escape(value),
        )
    )

    if filename:
        target = Path(filename)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(svg, encoding="utf-8")

    return svg


def generate_repo_strip(total_solutions: int, filename: Optional[Path] = None) -> str:
    """
    Generate the wide repository-solutions strip.

    This is a repository-level banner, not a platform badge: it spans the README
    content width and carries the generated solution count.
    """
    value = "{:,}".format(total_solutions) if total_solutions else "n/a"
    width, height = 1200, 72
    svg = (
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" '
        'viewBox="0 0 %d %d" role="img" aria-label="Competitive Programming Archive: %s curated solutions">'
        "<title>Competitive Programming Archive: %s curated solutions</title>"
        "<defs>"
        '<linearGradient id="repo-bg" x1="0" y1="0" x2="1" y2="0">'
        '<stop offset="0" stop-color="#101012"/>'
        '<stop offset="0.5" stop-color="#18181B"/>'
        '<stop offset="1" stop-color="#0D0D0F"/>'
        "</linearGradient>"
        '<linearGradient id="repo-gold" x1="0" y1="0" x2="1" y2="0">'
        '<stop offset="0" stop-color="#8A6F3D"/>'
        '<stop offset="0.5" stop-color="#F0D9A2"/>'
        '<stop offset="1" stop-color="#8A6F3D"/>'
        "</linearGradient>"
        "</defs>"
        '<rect x="0.5" y="0.5" width="%d" height="%d" rx="10" fill="url(#repo-bg)" stroke="#303035"/>'
        '<rect x="24" y="66" width="1152" height="1" fill="url(#repo-gold)" opacity="0.35"/>'
        '<g transform="translate(36 26)">'
        '<rect x="0" y="0" width="20" height="20" transform="rotate(45 10 10)" fill="none" '
        'stroke="#D6B36A" stroke-width="1.2"/>'
        '<path d="M6 6 L2 10 L6 14" fill="none" stroke="#F0D9A2" stroke-width="1.5" '
        'stroke-linecap="round" stroke-linejoin="round"/>'
        '<path d="M14 6 L18 10 L14 14" fill="none" stroke="#F0D9A2" stroke-width="1.5" '
        'stroke-linecap="round" stroke-linejoin="round"/>'
        "</g>"
        '<text x="80" y="31" font-family="ui-sans-serif, \'Segoe UI\', Arial, sans-serif" '
        'font-size="13" font-weight="600" fill="#F5F2EC">Competitive Programming Archive</text>'
        '<text x="80" y="49" font-family="ui-sans-serif, \'Segoe UI\', Arial, sans-serif" '
        'font-size="8.5" fill="#8A8A90">Solutions · Templates · Notes · Patterns</text>'
        '<path d="M430 36 q18 -9 36 0 t36 0 t36 0 t36 0" fill="none" stroke="#D6B36A" '
        'stroke-width="1" opacity="0.45"/>'
        '<circle cx="628" cy="36" r="2" fill="#D6B36A" opacity="0.8"/>'
        '<line x1="1010" y1="18" x2="1010" y2="54" stroke="#303035"/>'
        '<text x="1168" y="43" text-anchor="end" font-family="Georgia, \'Times New Roman\', serif" '
        'font-size="32" font-weight="700" fill="#F5F2EC">%s</text>'
        '<text x="1168" y="58" text-anchor="end" font-family="ui-sans-serif, \'Segoe UI\', Arial, sans-serif" '
        'font-size="8.5" fill="#D6B36A">Curated solutions</text>'
        "</svg>"
        % (width, height, width, height, _escape(value), _escape(value),
           width - 1, height - 1, _escape(value))
    )

    if filename:
        target = Path(filename)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(svg, encoding="utf-8")
    return svg


def _platform_entry(external_stats: list, name: str) -> Optional[Dict[str, Any]]:
    wanted = name.lower()
    for item in external_stats:
        if isinstance(item, dict) and str(item.get("platform", "")).lower() == wanted:
            return item
    return None


def _metric_value(entry: Optional[Dict[str, Any]], key: str) -> str:
    if not isinstance(entry, dict):
        return "n/a"
    metrics = entry.get("metrics")
    if not isinstance(metrics, dict):
        return "n/a"
    value = metrics.get(key)
    if isinstance(value, bool) or value is None:
        return "n/a"
    if isinstance(value, int):
        return "{:,}".format(value)
    if isinstance(value, float):
        return "{:,}".format(int(value)) if value.is_integer() else ("%.1f" % value)
    if isinstance(value, str) and value.strip():
        return value.strip()
    return "n/a"


def generate_all_badges(
    external_stats: list,
    repo_stats: Dict[str, Any],
    output_dir: Path,
) -> Dict[str, str]:
    """
    Generate one badge per coding platform plus the repository solutions badge.

    Every file is written even when a metric is unavailable, so the README never
    references a missing image; unavailable values read ``n/a``.
    """
    output_dir = Path(output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)
    badge_paths: Dict[str, str] = {}

    specs = (
        ("leetcode", "LeetCode", "solved", "leetcode-solved.svg"),
        ("codeforces", "Codeforces", "rating", "codeforces-rating.svg"),
        ("codechef", "CodeChef", "rating", "codechef-rating.svg"),
        ("hackerrank", "HackerRank", "total_challenges_solved", "hackerrank-solved.svg"),
        ("hackerearth", "HackerEarth", "solved", "hackerearth-solved.svg"),
        ("geeksforgeeks", "GeeksforGeeks", "solved", "geeksforgeeks-solved.svg"),
    )

    for slug, label, metric, filename in specs:
        entry = _platform_entry(external_stats, label)
        value = _metric_value(entry, metric)
        target = output_dir / filename
        generate_svg_badge(
            label=label,
            value=value,
            color=BADGE_ACCENTS[slug],
            logo=slug,
            filename=target,
        )
        badge_paths[slug] = str(target)

    total_solutions = 0
    if isinstance(repo_stats, dict):
        categories = repo_stats.get("by_category")
        if isinstance(categories, dict):
            raw = categories.get("solution", 0)
            if isinstance(raw, int) and not isinstance(raw, bool):
                total_solutions = raw
    repo_target = output_dir / "repo-solutions.svg"
    generate_repo_strip(total_solutions, repo_target)
    badge_paths["repo"] = str(repo_target)

    for badge_path in badge_paths.values():
        validate_badge_svg(Path(badge_path))

    return badge_paths


def validate_badge_svg(path: Path) -> bool:
    """
    Validate one generated badge before it can be committed.

    Raises ValueError for malformed XML, a missing SVG namespace/viewBox, or
    unsafe elements.
    """
    from xml.etree import ElementTree

    path = Path(path)
    try:
        root = ElementTree.fromstring(path.read_text(encoding="utf-8"))
    except (OSError, ElementTree.ParseError) as error:
        raise ValueError("Invalid badge SVG %s: %s" % (path.name, error)) from None

    if root.tag != "{http://www.w3.org/2000/svg}svg":
        raise ValueError("Badge %s is missing the SVG namespace" % path.name)
    if not root.get("viewBox"):
        raise ValueError("Badge %s is missing a viewBox" % path.name)
    for element in root.iter():
        tag = element.tag.rsplit("}", 1)[-1]
        if tag in ("script", "image", "foreignObject"):
            raise ValueError("Badge %s contains unsupported element %s" % (path.name, tag))
    return True
