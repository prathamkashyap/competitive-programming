"""Updated renderers for CodeChef and GeeksforGeeks profile figures."""

import math
from typing import Any, Dict, Optional, Tuple
from xml.sax.saxutils import escape, quoteattr

from .badge_assets import CODECHEF_BADGE_IMAGES, CODECHEF_DAILY_STREAK_GEM


def render_codechef_card(
    entry: Optional[Dict[str, Any]],
    helpers: Dict[str, Any],
) -> Tuple[int, int, str]:
    _metrics = helpers["metrics"]
    _has_data = helpers["has_data"]
    _display_int = helpers["display_int"]
    _integer = helpers["integer"]
    _logo = helpers["logo"]
    _unavailable = helpers["unavailable"]
    _doc = helpers["doc"]

    W, H = 720, 420
    BG, HDR, GOLD = "#F6F3EE", "#5B4638", "#FFBF00"
    INK, MUTED_CC, LINE = "#2B2118", "#7A6E63", "#E7E0D6"
    FONT = "Inter, 'Segoe UI', system-ui, -apple-system, Helvetica, Arial, sans-serif"
    username = str((entry or {}).get("username") or "prathamkashyap")
    profile_url = (entry or {}).get("profile_url")

    defs = """<defs>
  <linearGradient id="gemRim" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#DCEBFA"/><stop offset="1" stop-color="#9FBFE3"/></linearGradient>
  <linearGradient id="gemFace" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#7EAADB"/><stop offset="1" stop-color="#4A80BD"/></linearGradient>
  <filter id="sh" x="-30%" y="-30%" width="160%" height="160%"><feDropShadow dx="0" dy="2.5" stdDeviation="2.5" flood-color="#3B2A1A" flood-opacity="0.22"/></filter>
  <clipPath id="card"><rect width="720" height="420" rx="14"/></clipPath>
</defs>"""

    body = [
        '<g clip-path="url(#card)">',
        '<rect width="720" height="420" fill="%s"/>' % BG,
        '<rect width="720" height="74" fill="%s"/>' % HDR,
        '<rect y="74" width="720" height="3" fill="%s"/>' % GOLD,
        "</g>",
        '<rect x="0.5" y="0.5" width="719" height="419" rx="14" fill="none" stroke="#D9D0C4"/>',
        _logo("codechef", 34, 17, 38.4, "#FFFFFF"),
        '<text x="80" y="38" font-size="20" fill="#FFFFFF" font-weight="700" letter-spacing="-0.3">CodeChef</text>',
    ]
    if isinstance(profile_url, str) and profile_url:
        body.append(
            '<a href=%s><text x="80" y="55" font-size="9.5" fill="#E3D6C8" font-family="ui-monospace, \'SFMono-Regular\', Menlo, Consolas, monospace">@%s</text></a>'
            % (quoteattr(profile_url), escape(username))
        )
    else:
        body.append(
            '<text x="80" y="55" font-size="9.5" fill="#E3D6C8" font-family="ui-monospace, \'SFMono-Regular\', Menlo, Consolas, monospace">@%s</text>'
            % escape(username)
        )

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "CodeChef", 36, 200)
        return W, H, _doc(W, H, "CodeChef profile figure", "CodeChef statistics unavailable.", body, defs, font_family=FONT, xmlns_xlink=True)

    rating = _display_int(metrics.get("rating"))
    max_rating = _display_int(metrics.get("max_rating"))
    stars = _integer(metrics.get("stars"))
    league = metrics.get("league")
    global_rank = _display_int(metrics.get("global_rank"))
    solved = _display_int(metrics.get("solved"))
    dsa_rating = _display_int(metrics.get("dsa_rating"))
    dsa_rank = _display_int(metrics.get("dsa_global_rank"))

    stars_val = stars if stars is not None and stars > 0 else 1
    star_pill = "%d★" % stars_val
    pill_title = "MASTER" if stars_val >= 5 else "CODER"
    body.append('<g transform="translate(560 24)">')
    body.append('<rect width="124" height="28" rx="5" fill="#FFFFFF"/>')
    body.append('<rect x="3" y="3" width="38" height="22" rx="3.5" fill="%s"/>' % GOLD)
    body.append('<text x="22" y="18.6" font-size="12.5" fill="%s" font-weight="800" text-anchor="middle">%s</text>' % (INK, escape(star_pill)))
    body.append('<text x="52" y="18.4" font-size="10" fill="%s" font-weight="700" letter-spacing="1.6">%s</text>' % (HDR, pill_title))
    body.append("</g>")

    body.append('<rect x="36" y="96" width="262" height="134" rx="8" fill="#FFFFFF" stroke="%s"/>' % LINE)
    body.append('<text x="52" y="118" font-size="7.6" fill="%s" font-weight="700" letter-spacing="1.8">OVERALL RATING</text>' % MUTED_CC)
    body.append('<text x="48" y="178" font-size="66" fill="%s" font-weight="800" letter-spacing="-2">%s</text>' % (INK, rating or "n/a"))
    body.append('<text x="282" y="118" font-size="7.6" fill="%s" letter-spacing="1" text-anchor="end">HIGHEST %s</text>' % (MUTED_CC, max_rating or "n/a"))

    star_polys = []
    for idx in range(min(stars_val, 7)):
        cx = 44.0 + idx * 19.0
        cy = 203.0
        pts = []
        for k in range(10):
            rad = 7.6 if k % 2 == 0 else 3.2
            ang = math.radians(-90 + k * 36)
            pts.append("%.2f,%.2f" % (cx + rad * math.cos(ang), cy + rad * math.sin(ang)))
        star_polys.append('<polygon points="%s" fill="%s" stroke="#D99A00" stroke-width="0.9" stroke-linejoin="round"/>' % (" ".join(pts), GOLD))
    body.append('<g transform="translate(8 0)">%s</g>' % "".join(star_polys))
    star_label_x = 57 + min(stars_val, 7) * 19
    body.append('<text x="%d" y="206.5" font-size="9" fill="%s" font-weight="700" letter-spacing="1.2">%d STAR</text>' % (star_label_x, HDR, stars_val))

    body.append('<rect x="36" y="242" width="262" height="66" rx="8" fill="#FFFFFF" stroke="%s"/>' % LINE)
    body.append('<path d="M44,242.5 a7.5,7.5 0 0 0 -7.5,7.5 v50 a7.5,7.5 0 0 0 7.5,7.5 h-4 v-65 z" fill="%s"/><path d="M44,242 Q36,242 36,250 V300 Q36,308 44,308 H40 V242 Z" fill="%s"/>' % (HDR, HDR))
    body.append('<text x="54" y="262" font-size="7.4" fill="%s" font-weight="700" letter-spacing="1.8">DSA MONDAY</text>' % HDR)
    body.append('<text x="54" y="287" font-size="24" fill="%s" font-weight="800">%s</text>' % (INK, dsa_rating or "n/a"))
    body.append('<text x="54" y="300" font-size="6.6" fill="%s" letter-spacing="1.2">CONTEST RATING</text>' % MUTED_CC)
    body.append('<line x1="176" y1="256" x2="176" y2="296" stroke="%s"/>' % LINE)
    body.append('<text x="190" y="262" font-size="7.4" fill="%s" letter-spacing="1.4">RANK</text>' % MUTED_CC)
    body.append('<text x="190" y="290" font-size="20" fill="#3366CC" font-weight="700">%s</text>' % ("#%s" % dsa_rank if dsa_rank else "n/a"))

    body.append('<rect x="36" y="320" width="125" height="66" rx="8" fill="#FFFFFF" stroke="%s"/>' % LINE)
    body.append('<text x="50" y="340" font-size="6.8" fill="%s" letter-spacing="1.3">GLOBAL RANK</text>' % MUTED_CC)
    body.append('<text x="50" y="370" font-size="20" fill="#3366CC" font-weight="700">%s</text>' % ("#%s" % global_rank if global_rank else "n/a"))
    body.append('<rect x="173" y="320" width="125" height="66" rx="8" fill="#FFFFFF" stroke="%s"/>' % LINE)
    body.append('<text x="187" y="340" font-size="6.8" fill="%s" letter-spacing="1.3">PROBLEMS SOLVED</text>' % MUTED_CC)
    body.append('<text x="187" y="370" font-size="20" fill="%s" font-weight="700">%s</text>' % (INK, solved or "n/a"))

    body.append('<text x="330" y="104" font-size="8" fill="%s" font-weight="700" letter-spacing="1.8">BADGES</text>' % HDR)
    body.append('<text x="684" y="104" font-size="8" fill="%s" letter-spacing="1" text-anchor="end">4 EARNED</text>' % MUTED_CC)

    def _badge_card(tx: int, ty: int, top_col: str, art: str, cat: str, title_txt: str, sub_txt: str) -> str:
        return (
            '<g transform="translate(%d %d)">'
            '<rect width="172" height="132" rx="8" fill="#FFFFFF"/>'
            '<path d="M0,8 a8,8 0 0 1 8,-8 h156 a8,8 0 0 1 8,8 v-4.5 h-172 z" fill="%s"/>'
            '<path d="M0,3.5 v-0 Q0,0 8,0 h156 Q172,0 172,3.5 Z" fill="%s"/>'
            '<rect x="0.5" y="0.5" width="171" height="131" rx="7.5" fill="none" stroke="%s"/>'
            '<circle cx="86" cy="49" r="38" fill="#F4EEE6"/>'
            '%s'
            '<text x="86" y="101" font-size="6.6" fill="%s" font-weight="700" letter-spacing="1.5" text-anchor="middle">%s</text>'
            '<text x="86" y="114" font-size="10.5" fill="%s" font-weight="700" text-anchor="middle">%s</text>'
            '<text x="86" y="125" font-size="7.2" fill="%s" text-anchor="middle">%s</text>'
            '</g>'
        ) % (tx, ty, top_col, top_col, LINE, art, MUTED_CC, escape(cat), INK, escape(title_txt), MUTED_CC, escape(sub_txt))

    dl_uri = CODECHEF_BADGE_IMAGES.get("diamond_league", "")
    ps_uri = CODECHEF_BADGE_IMAGES.get("problem_solver_diamond", "")
    gs_uri = CODECHEF_BADGE_IMAGES.get("gold_streak", "")
    league_title = str(league) if league else "Diamond League"
    body.append(_badge_card(
        330, 114, "#6FA3DC",
        '<image x="47" y="19.3" width="78" height="61.5" href="%s" xlink:href="%s" filter="url(#sh)"/>' % (dl_uri, dl_uri),
        "LEAGUE", league_title, "Current league",
    ))
    body.append(_badge_card(
        512, 114, "#6FA3DC",
        CODECHEF_DAILY_STREAK_GEM,
        "DAILY STREAK", "Diamond Badge", "Daily coding streak",
    ))
    body.append(_badge_card(
        330, 254, "#6FA3DC",
        '<image x="47" y="11" width="78" height="78" href="%s" xlink:href="%s" filter="url(#sh)"/>' % (ps_uri, ps_uri),
        "PROBLEM SOLVER", "Diamond Badge", "%s problems solved" % (solved or "0"),
    ))
    body.append(_badge_card(
        512, 254, GOLD,
        '<image x="47" y="13.5" width="78" height="73" href="%s" xlink:href="%s" filter="url(#sh)"/>' % (gs_uri, gs_uri),
        "STREAK", "Gold Streak Badge", "50-day coding streak",
    ))
    body.append('<text x="36" y="404" font-size="7" fill="#9A8E82">codechef.com/users/%s</text>' % escape(username))

    desc = (
        "CodeChef profile of %s: %d Star, overall rating %s (highest %s), DSA Monday rating %s rank %s, "
        "global rank %s, %s problems solved."
        % (
            username, stars_val, rating or "n/a", max_rating or "n/a",
            dsa_rating or "n/a", ("#%s" % dsa_rank) if dsa_rank else "n/a",
            ("#%s" % global_rank) if global_rank else "n/a", solved or "n/a",
        )
    )
    return W, H, _doc(W, H, "CodeChef profile figure", desc, body, defs, font_family=FONT, xmlns_xlink=True)


def render_geeksforgeeks_card(
    entry: Optional[Dict[str, Any]],
    helpers: Dict[str, Any],
) -> Tuple[int, int, str]:
    _metrics = helpers["metrics"]
    _has_data = helpers["has_data"]
    _display_int = helpers["display_int"]
    _integer = helpers["integer"]
    _logo = helpers["logo"]
    _unavailable = helpers["unavailable"]
    _doc = helpers["doc"]

    W, H = 720, 420
    BG, PANEL, LINE, INK, MUTED_GFG = "#0E1611", "#152119", "#24382B", "#EEF5EF", "#8FA596"
    FONT = "Nunito, Inter, 'Segoe UI', system-ui, -apple-system, Helvetica, Arial, sans-serif"
    username = str((entry or {}).get("username") or "prathamkashyap")
    profile_url = (entry or {}).get("profile_url")

    defs = """<defs>
<clipPath id="card"><rect width="720" height="420" rx="14"/></clipPath>
<clipPath id="bar"><rect x="334" y="230" width="332" height="14" rx="7"/></clipPath>
<linearGradient id="hd" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#2F8D46"/><stop offset="1" stop-color="#1F6B34"/></linearGradient>
<linearGradient id="dial" x1="0" y1="1" x2="1" y2="0"><stop offset="0" stop-color="#1F7A3A"/><stop offset="0.6" stop-color="#2F9E4F"/><stop offset="1" stop-color="#6BE08A"/></linearGradient>
<linearGradient id="f1" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#FF7A1A"/><stop offset="1" stop-color="#E5281B"/></linearGradient>
<linearGradient id="f2" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#FFD84A"/><stop offset="1" stop-color="#FF9A1F"/></linearGradient>
<radialGradient id="fg" cx="0.5" cy="0.5" r="0.5"><stop offset="0" stop-color="#FF7A1A" stop-opacity="0.45"/><stop offset="1" stop-color="#FF7A1A" stop-opacity="0"/></radialGradient>
<radialGradient id="dg" cx="0.5" cy="0.5" r="0.5"><stop offset="0" stop-color="#46C26A" stop-opacity="0.16"/><stop offset="1" stop-color="#46C26A" stop-opacity="0"/></radialGradient>
</defs>"""

    body = [
        '<g clip-path="url(#card)">',
        '<rect width="720" height="420" fill="%s"/>' % BG,
        '<rect width="720" height="68" fill="url(#hd)"/>',
        "</g>",
        '<rect x="0.5" y="0.5" width="719" height="419" rx="14" fill="none" stroke="%s"/>' % LINE,
        _logo("geeksforgeeks", 34, 14, 42.0, "#FFFFFF"),
        '<text x="86" y="36" font-size="19" fill="#FFFFFF" font-weight="800">GeeksforGeeks</text>',
    ]
    if isinstance(profile_url, str) and profile_url:
        body.append(
            '<a href=%s><text x="86" y="52" font-size="9.5" fill="#CDEBD4" font-family="ui-monospace, \'SFMono-Regular\', Menlo, Consolas, monospace">@%s</text></a>'
            % (quoteattr(profile_url), escape(username))
        )
    else:
        body.append(
            '<text x="86" y="52" font-size="9.5" fill="#CDEBD4" font-family="ui-monospace, \'SFMono-Regular\', Menlo, Consolas, monospace">@%s</text>'
            % escape(username)
        )

    metrics = _metrics(entry)
    if not _has_data(entry):
        body += _unavailable(entry, "GeeksforGeeks", 36, 200)
        return W, H, _doc(W, H, "GeeksforGeeks profile figure", "GeeksforGeeks statistics unavailable.", body, defs, font_family=FONT)

    score = _display_int(metrics.get("coding_score"))
    solved_num = _integer(metrics.get("solved"))
    solved = _display_int(metrics.get("solved"))
    basic = _integer(metrics.get("basic_solved"))
    easy = _integer(metrics.get("easy_solved"))
    medium = _integer(metrics.get("medium_solved"))
    hard = _integer(metrics.get("hard_solved"))
    active_days = _display_int(metrics.get("active_days_2026"))
    current = _display_int(metrics.get("current_streak_days"))
    potd = _display_int(metrics.get("potd_solved"))
    monthly = _display_int(metrics.get("monthly_score"))
    submissions = _display_int(metrics.get("submissions_2026"))

    body.append('<rect x="36" y="86" width="264" height="216" rx="10" fill="%s" stroke="%s"/>' % (PANEL, LINE))
    body.append('<circle cx="168" cy="210" r="78" fill="url(#dg)"/>')
    body.append('<path d="M98.72,250.00 A80,80 0 1 1 237.28,250.00" fill="none" stroke="#21362A" stroke-width="12" stroke-linecap="round"/>')
    body.append('<path d="M98.72,250.00 A80,80 0 1 1 237.28,250.00" fill="none" stroke="url(#dial)" stroke-width="12" stroke-linecap="round"/>')
    ticks = []
    for i in range(25):
        ang = math.radians(150 + i * 10)
        is_major = (i % 4 == 0)
        r_out = 66.0
        r_in = 58.0 if is_major else 62.0
        col = "#46C26A" if is_major else "#3C5A45"
        sw = "1.6" if is_major else "1"
        ticks.append('<line x1="%.2f" y1="%.2f" x2="%.2f" y2="%.2f" stroke="%s" stroke-width="%s" stroke-linecap="round"/>' % (
            168.0 + r_out * math.cos(ang), 210.0 + r_out * math.sin(ang),
            168.0 + r_in * math.cos(ang), 210.0 + r_in * math.sin(ang),
            col, sw,
        ))
    body.append("".join(ticks))
    body.append('<text x="168" y="184" font-size="7.2" fill="#46C26A" font-weight="800" letter-spacing="2" text-anchor="middle">CODING SCORE</text>')
    body.append('<text x="168" y="228" font-size="44" fill="%s" font-weight="800" text-anchor="middle" letter-spacing="-1.5">%s</text>' % (INK, score or "n/a"))
    body.append('<rect x="118" y="238" width="100" height="22" rx="11" fill="#1C3324" stroke="#2F6B40"/>')
    body.append('<text x="168" y="252.5" font-size="9" fill="%s" font-weight="700" text-anchor="middle"><tspan fill="#46C26A" font-weight="800">%s</tspan> problems solved</text>' % (INK, solved or "n/a"))

    body.append('<rect x="316" y="86" width="368" height="216" rx="10" fill="%s" stroke="%s"/>' % (PANEL, LINE))
    body.append('<text x="334" y="110" font-size="7.6" fill="%s" font-weight="800" letter-spacing="1.8">PROBLEMS BY DIFFICULTY</text>' % MUTED_GFG)
    body.append('<text x="666" y="110" font-size="8" fill="%s" text-anchor="end">%s total</text>' % (MUTED_GFG, solved or "n/a"))

    diff_cols = (
        ("BASIC", basic, "#9BE3AE"),
        ("EASY", easy, "#4CC46E"),
        ("MEDIUM", medium, "#2F9E4F"),
        ("HARD", hard, "#F2A33A"),
    )
    diff_total = sum(v for _, v, _ in diff_cols if v is not None)
    denom = solved_num if (solved_num and solved_num > 0) else (diff_total if diff_total > 0 else 1)
    top_label, top_val = "Medium", 0
    for lbl, val, _ in diff_cols:
        if val is not None and val > top_val:
            top_label, top_val = lbl.title(), val

    mini_cards = []
    for idx, (lbl, val, col) in enumerate(diff_cols):
        cx = idx * 85
        is_top = (val is not None and val == top_val and top_val > 0)
        card_bg = "#1C3324" if is_top else "#1A2A20"
        card_stroke = "#2F9E4F" if is_top else LINE
        pct = round(100.0 * val / denom) if val is not None else 0
        mini_cards.append(
            '<rect x="%d" y="0" width="77" height="80" rx="8" fill="%s" stroke="%s"/>'
            '<path d="M%d,8 Q%d,0 %d,0 H%d Q%d,0 %d,8 V4 H%d Z" fill="%s"/>'
            '<path d="M%.1f,4 Q%.1f,0.5 %d,0.5 H%d Q%.1f,0.5 %.1f,4 Z" fill="%s"/>'
            '<text x="%d" y="21" font-size="6.8" fill="%s" font-weight="800" letter-spacing="1.1">%s</text>'
            '<text x="%d" y="49" font-size="22" fill="%s" font-weight="800">%s</text>'
            '<text x="%d" y="67" font-size="8" fill="%s">%d%% of solved</text>'
            % (
                cx, card_bg, card_stroke,
                cx, cx, cx + 8, cx + 69, cx + 77, cx + 77, cx, col,
                cx + 0.5, cx + 0.5, cx + 8, cx + 69, cx + 76.5, cx + 76.5, col,
                cx + 10, col, lbl,
                cx + 10, INK, ("{:,}".format(val) if val is not None else "n/a"),
                cx + 10, MUTED_GFG, pct,
            )
        )
    body.append('<g transform="translate(334 124)">%s</g>' % "".join(mini_cards))

    bar_rects = []
    bx = 334.0
    for _, val, col in diff_cols:
        if val is not None and diff_total > 0:
            bw = 332.0 * val / diff_total
            bar_rects.append('<rect x="%.2f" y="230" width="%.2f" height="14" fill="%s"/>' % (bx, bw, col))
            bx += bw
    body.append('<g clip-path="url(#bar)">%s</g>' % "".join(bar_rects))
    top_pct = round(100.0 * top_val / denom) if top_val > 0 else 0
    body.append('<text x="334" y="270" font-size="8.5" fill="%s">%s problems make up <tspan fill="#46C26A" font-weight="800">%d%%</tspan> of everything solved</text>' % (
        MUTED_GFG, escape(top_label), top_pct,
    ))

    body.append('<rect x="36" y="316" width="648" height="80" rx="10" fill="%s" stroke="%s"/>' % (PANEL, LINE))
    body.append('<rect x="36" y="316" width="648" height="80" rx="10" fill="#FF7A1A" fill-opacity="0.05"/>')
    body.append('<circle cx="86" cy="356" r="36" fill="url(#fg)"/>')
    body.append(
        '<g transform="translate(86 358) scale(1.05)">'
        '<path d="M0,-32 C6,-22 18,-15 18,0 C18,13 10,21 0,21 C-10,21 -18,13 -18,0 C-18,-9 -12,-14 -9,-20 C-8,-13 -5,-10 -2,-9 C-4,-17 -2,-26 0,-32 Z" fill="url(#f1)"/>'
        '<path d="M1,-16 C5,-9 12,-5 12,4 C12,12 7,17 0,17 C-7,17 -12,12 -12,5 C-12,0 -9,-3 -7,-6 C-6,-2 -4,0 -2,0 C-3,-6 -1,-12 1,-16 Z" fill="url(#f2)"/>'
        '<path d="M0,-1 C3,3 6,6 6,10 C6,14 3.5,16 0,16 C-3.5,16 -6,14 -6,10 C-6,7 -3,4 0,-1 Z" fill="#FFF3B0"/>'
        "</g>"
    )
    body.append('<text x="128" y="352" font-size="26" fill="#FFB547" font-weight="800">%s<tspan font-size="13" fill="%s" dx="5">day streak</tspan></text>' % (current or "n/a", INK))
    body.append('<text x="128" y="372" font-size="8.5" fill="%s">Current &amp; longest · <tspan fill="%s" font-weight="700">%s</tspan> active days · <tspan fill="%s" font-weight="700">%s</tspan> POTDs solved</text>' % (
        MUTED_GFG, INK, active_days or "n/a", INK, potd or "n/a",
    ))
    body.append('<line x1="408" y1="332" x2="408" y2="380" stroke="%s"/>' % LINE)
    body.append('<text x="428" y="350" font-size="7" fill="%s" letter-spacing="1.3" font-weight="700">MONTHLY SCORE</text>' % MUTED_GFG)
    body.append('<text x="428" y="374" font-size="20" fill="%s" font-weight="800">%s</text>' % (INK, monthly or "n/a"))
    body.append('<line x1="540" y1="332" x2="540" y2="380" stroke="%s"/>' % LINE)
    body.append('<text x="560" y="350" font-size="7" fill="%s" letter-spacing="1.3" font-weight="700">2026 SUBMISSIONS</text>' % MUTED_GFG)
    body.append('<text x="560" y="374" font-size="20" fill="%s" font-weight="800">%s</text>' % (INK, submissions or "n/a"))
    body.append('<text x="36" y="410" font-size="7" fill="#5E7465">geeksforgeeks.org/profile/%s</text>' % escape(username))

    desc = (
        "GeeksforGeeks profile of %s: coding score %s, %s problems solved (Basic %s, Easy %s, Medium %s, Hard %s), "
        "%s-day streak across %s active days with %s POTDs solved, monthly score %s, %s submissions in 2026."
        % (
            username, score or "n/a", solved or "n/a",
            basic if basic is not None else "n/a", easy if easy is not None else "n/a",
            medium if medium is not None else "n/a", hard if hard is not None else "n/a",
            current or "n/a", active_days or "n/a", potd or "n/a",
            monthly or "n/a", submissions or "n/a",
        )
    )
    return W, H, _doc(W, H, "GeeksforGeeks profile figure", desc, body, defs, font_family=FONT)
