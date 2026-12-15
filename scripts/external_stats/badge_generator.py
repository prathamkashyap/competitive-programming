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


def generate_repo_strip(
    total_solutions: int,
    filename: Optional[Path] = None,
    repo_stats: Optional[Dict[str, Any]] = None,
) -> str:
    """
    Generate the repository overview card (1200x208) for the README hero.

    All counts, Codeforces rating distribution, and language composition are
    data-bound to ``repo_stats`` (from ``docs/generated/stats.json``).
    """
    stats = repo_stats if isinstance(repo_stats, dict) else {}
    width, height = 1200, 208
    font_sans = "-apple-system, BlinkMacSystemFont, Segoe UI, Helvetica, Arial, sans-serif"
    font_mono = "ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"

    total_str = "{:,}".format(total_solutions) if total_solutions else "0"
    label_x = 32 + len(total_str) * 23 + 17

    platform_display = {
        "codeforces": "Codeforces",
        "hackerrank": "HackerRank",
        "leetcode": "LeetCode",
        "codechef": "CodeChef",
        "hackerearth": "HackerEarth",
        "geeksforgeeks": "GeeksforGeeks",
    }
    by_platform = stats.get("by_platform") if isinstance(stats.get("by_platform"), dict) else {}
    platform_items = [
        (platform_display.get(k.lower(), k.capitalize()), v)
        for k, v in by_platform.items()
        if isinstance(v, int) and v > 0
    ]
    platform_items.sort(key=lambda item: (-item[1], item[0].lower()))
    platform_line = (
        " · ".join(f"{count:,} {name}" for name, count in platform_items)
        if platform_items
        else "Curated solutions"
    )
    platform_desc = (
        ", ".join(f"{count:,} {name}" for name, count in platform_items)
        if platform_items
        else "curated"
    )

    by_category = stats.get("by_category") if isinstance(stats.get("by_category"), dict) else {}
    templates_count = by_category.get("template", 0) if isinstance(by_category.get("template"), int) else 0
    doc_counts = stats.get("documentation_counts") if isinstance(stats.get("documentation_counts"), dict) else {}
    notes_count = doc_counts.get("notes", 0) if isinstance(doc_counts.get("notes"), int) else 0
    pattern_count = doc_counts.get("pattern_guides", 0) if isinstance(doc_counts.get("pattern_guides"), int) else 0
    interview_count = doc_counts.get("interview_guides", 0) if isinstance(doc_counts.get("interview_guides"), int) else 0

    chip_specs = [
        (templates_count, "templates", 72),
        (notes_count, "notes", 50),
        (pattern_count, "pattern guides", 101),
        (interview_count, "interview guides", 112),
    ]
    chips_markup = []
    chip_x = 32
    for cnt, lbl, base_w in chip_specs:
        cnt_str = str(cnt)
        chip_w = base_w + len(cnt_str) * 7
        chips_markup.append(
            f'<rect x="{chip_x}" y="146" width="{chip_w}" height="30" rx="6" '
            f'fill="#161B22" stroke="#30363D"/>'
            f'<text x="{chip_x + 11}" y="165.5" font-family="{font_sans}" '
            f'font-size="12" font-weight="700" fill="#E6EDF3">{_escape(cnt_str)}'
            f'<tspan dx="5" font-weight="400" fill="#8B949E" font-size="11">'
            f'{_escape(lbl)}</tspan></text>'
        )
        chip_x += chip_w + 8

    # Codeforces rating distribution
    cf_bands = [
        ("800-999", "800", "#9CA3AF"),
        ("1000-1199", "1000", "#9CA3AF"),
        ("1200-1399", "1200", "#3FB950"),
        ("1400-1599", "1400", "#22B8CF"),
        ("1600-1799", "1600", "#4C8DFF"),
        ("1800-1999", "1800", "#4C8DFF"),
        ("2000+", "2000+", "#B67CFF"),
    ]
    cf_counts = stats.get("codeforces_by_rating") if isinstance(stats.get("codeforces_by_rating"), dict) else {}
    max_cf = max((cf_counts.get(k, 0) for k, _, _ in cf_bands), default=0)

    bars_markup = []
    band_desc_parts = []
    for idx, (band_key, short_lbl, color) in enumerate(cf_bands):
        cnt = cf_counts.get(band_key, 0)
        if not isinstance(cnt, int):
            cnt = 0
        band_desc_parts.append(f"{band_key} {cnt}")
        bar_x = 492.0 + idx * 54.0
        center_x = bar_x + 22.0
        if max_cf > 0 and cnt > 0:
            bar_h = max(2.0, round((cnt / max_cf) * 78.0, 1))
            bar_y = round(170.0 - bar_h, 1)
            val_y = round(bar_y - 6.0, 1)
            bars_markup.append(
                f'<rect x="{bar_x:.1f}" y="{bar_y:.1f}" width="44.0" height="{bar_h:.1f}" '
                f'rx="3" fill="{color}" fill-opacity=".9"/>'
                f'<text x="{center_x:.1f}" y="{val_y:.1f}" text-anchor="middle" '
                f'font-family="{font_sans}" font-size="11" font-weight="600" '
                f'fill="#E6EDF3">{cnt}</text>'
            )
        else:
            bars_markup.append(
                f'<text x="{center_x:.1f}" y="164.0" text-anchor="middle" '
                f'font-family="{font_sans}" font-size="11" font-weight="600" '
                f'fill="#6E7681">0</text>'
            )
        bars_markup.append(
            f'<text x="{center_x:.1f}" y="186" text-anchor="middle" '
            f'font-family="{font_mono}" font-size="10" fill="#8B949E">'
            f'{_escape(short_lbl)}</text>'
        )

    # Language composition
    lang_colors = {"C++": "#F34B7D", "Java": "#B07219", "Python": "#3572A5"}
    by_language = stats.get("by_language") if isinstance(stats.get("by_language"), dict) else {}
    lang_items = [
        (lang, cnt)
        for lang, cnt in by_language.items()
        if isinstance(cnt, int) and cnt > 0
    ]
    lang_items.sort(key=lambda item: (-item[1], item[0].lower()))
    total_files = stats.get("total_files") if isinstance(stats.get("total_files"), int) else sum(c for _, c in lang_items)
    if not total_files:
        total_files = total_solutions

    lang_bar_markup = []
    lang_legend_markup = []
    if lang_items:
        total_lang = sum(c for _, c in lang_items)
        gap = 1.5
        avail_w = 248.0 - gap * max(0, len(lang_items) - 1)
        widths = [max(2.5, round((cnt / total_lang) * avail_w, 1)) for _, cnt in lang_items]
        diff = round(avail_w - sum(widths), 1)
        if widths:
            max_idx = max(range(len(widths)), key=lambda i: widths[i])
            widths[max_idx] = round(max(2.5, widths[max_idx] + diff), 1)

        seg_x = 920.0
        leg_x = 924.0
        for (lang, cnt), seg_w in zip(lang_items, widths):
            color = lang_colors.get(lang, "#8B949E")
            lang_bar_markup.append(
                f'<rect x="{seg_x:.1f}" y="76" width="{seg_w:.1f}" height="8" rx="2" fill="{color}"/>'
            )
            seg_x += seg_w + gap

            lang_legend_markup.append(
                f'<circle cx="{_fmt(leg_x)}" cy="101" r="3.5" fill="{color}"/>'
                f'<text x="{_fmt(leg_x + 8)}" y="105" font-family="{font_sans}" '
                f'font-size="11" fill="#E6EDF3">{_escape(lang)}'
                f'<tspan dx="4" fill="#8B949E">{cnt}</tspan></text>'
            )
            leg_x += max(68.0, len(lang) * 7.0 + len(str(cnt)) * 7.0 + 30.0)
        lang_desc = ", ".join(f"{lang} {cnt}" for lang, cnt in lang_items)
    else:
        lang_bar_markup.append(
            '<rect x="920.0" y="76" width="248.0" height="8" rx="2" fill="#21262D"/>'
        )
        lang_desc = "none"

    # Summary rows
    if max_cf > 0:
        best_band, best_cnt = max(
            ((k, cf_counts.get(k, 0)) for k, _, _ in cf_bands),
            key=lambda item: item[1],
        )
        most_solved_val = f"{best_band.replace('-', '–')} · {best_cnt}"
        rated_1400_plus = sum(
            cf_counts.get(k, 0)
            for k in ("1400-1599", "1600-1799", "1800-1999", "2000+")
            if isinstance(cf_counts.get(k, 0), int)
        )
        rated_1400_val = f"{rated_1400_plus} solutions"
        hardest_val = "—"
        for band_key, _, _ in reversed(cf_bands):
            cnt = cf_counts.get(band_key, 0)
            if isinstance(cnt, int) and cnt > 0:
                hardest_val = f"{band_key.replace('-', '–')} · {cnt}"
                break
    else:
        most_solved_val = "—"
        rated_1400_val = "0 solutions"
        hardest_val = "—"

    title_text = f"competitive-programming: {total_str} solutions in the library"
    desc_text = (
        f"{total_str} solutions ({platform_desc}), {templates_count} templates, "
        f"{notes_count} notes, {pattern_count} pattern guides. "
        f"Codeforces solutions by rating band: {', '.join(band_desc_parts)}. "
        f"Languages: {lang_desc}."
    )

    svg = (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" role="img" aria-labelledby="t d">'
        f'<title id="t">{_escape(title_text)}</title>'
        f'<desc id="d">{_escape(desc_text)}</desc>'
        '<rect x=".5" y=".5" width="1199" height="207" rx="12" fill="#0D1117" stroke="#30363D"/>'
        '<g transform="translate(32 30)"><rect width="26" height="26" rx="7" fill="#161B22" stroke="#30363D"/>'
        '<path d="M10 8 L5.5 13 L10 18 M16 8 L20.5 13 L16 18" fill="none" stroke="#3FB950" '
        'stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"/></g>'
        f'<text x="70" y="42" font-family="{font_mono}" font-size="13" fill="#E6EDF3">'
        '<tspan fill="#8B949E">prathamkashyap /</tspan> '
        '<tspan font-weight="700">competitive-programming</tspan></text>'
        f'<text x="70" y="59" font-family="{font_sans}" font-size="11" fill="#6E7681">'
        'Solution library · contest templates · revision notes</text>'
        f'<text x="32" y="122" font-family="{font_sans}" font-size="40" font-weight="700" '
        f'fill="#E6EDF3" letter-spacing="-1">{_escape(total_str)}</text>'
        f'<text x="{label_x}" y="105" font-family="{font_sans}" font-size="12" font-weight="600" '
        'fill="#E6EDF3">solutions in the library</text>'
        f'<text x="{label_x}" y="121" font-family="{font_sans}" font-size="11" fill="#8B949E">'
        f'{_escape(platform_line)}</text>'
        + "".join(chips_markup)
        + '<line x1="462" y1="28" x2="462" y2="180" stroke="#30363D"/>'
        f'<text x="492" y="42" font-family="{font_sans}" font-size="12" font-weight="600" '
        'fill="#E6EDF3">Codeforces solutions by problem rating</text>'
        f'<text x="492" y="59" font-family="{font_sans}" font-size="11" fill="#6E7681">'
        'bars use Codeforces rank colours</text>'
        '<line x1="492" y1="144.7" x2="860" y2="144.7" stroke="#30363D" stroke-dasharray="2 4"/>'
        '<line x1="492" y1="119.4" x2="860" y2="119.4" stroke="#30363D" stroke-dasharray="2 4"/>'
        + "".join(bars_markup)
        + '<line x1="492" y1="170.5" x2="860" y2="170.5" stroke="#30363D"/>'
        '<line x1="890" y1="28" x2="890" y2="180" stroke="#30363D"/>'
        f'<text x="920" y="42" font-family="{font_sans}" font-size="12" font-weight="600" '
        'fill="#E6EDF3">Composition</text>'
        f'<text x="920" y="59" font-family="{font_sans}" font-size="11" fill="#6E7681">'
        f'{total_files:,} code files</text>'
        + "".join(lang_bar_markup)
        + "".join(lang_legend_markup)
        + f'<text x="920" y="130" font-family="{font_sans}" font-size="11" fill="#8B949E">Most solved band</text>'
        f'<text x="1168" y="130" text-anchor="end" font-family="{font_sans}" font-size="11" font-weight="600" fill="#E6EDF3">{_escape(most_solved_val)}</text>'
        '<line x1="920" y1="138" x2="1168" y2="138" stroke="#21262D"/>'
        f'<text x="920" y="152" font-family="{font_sans}" font-size="11" fill="#8B949E">Rated 1400+</text>'
        f'<text x="1168" y="152" text-anchor="end" font-family="{font_sans}" font-size="11" font-weight="600" fill="#E6EDF3">{_escape(rated_1400_val)}</text>'
        '<line x1="920" y1="160" x2="1168" y2="160" stroke="#21262D"/>'
        f'<text x="920" y="174" font-family="{font_sans}" font-size="11" fill="#8B949E">Hardest</text>'
        f'<text x="1168" y="174" text-anchor="end" font-family="{font_sans}" font-size="11" font-weight="600" fill="#E6EDF3">{_escape(hardest_val)}</text>'
        '<line x1="920" y1="182" x2="1168" y2="182" stroke="#21262D"/>'
        "</svg>"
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
    generate_repo_strip(total_solutions, repo_target, repo_stats=repo_stats)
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
