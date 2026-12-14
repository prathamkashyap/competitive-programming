"""Updated renderer for Topic & Skill Mastery three-ring SVG."""

from typing import Any, Dict, Optional, Tuple
from xml.sax.saxutils import escape


def _hex_to_rgb(hex_color: str) -> Tuple[int, int, int]:
    h = hex_color.lstrip("#")
    return int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16)


def _lerp_hex(c1: str, c2: str, t: float) -> str:
    r1, g1, b1 = _hex_to_rgb(c1)
    r2, g2, b2 = _hex_to_rgb(c2)
    r = round(r1 + (r2 - r1) * t)
    g = round(g1 + (g2 - g1) * t)
    b = round(b1 + (b2 - b1) * t)
    return "#%02X%02X%02X" % (r, g, b)


def render_mastery_card(
    entry: Optional[Dict[str, Any]],
    helpers: Dict[str, Any],
) -> Tuple[int, int, str]:
    _normalize_topics = helpers["normalize_topics"]
    _metrics = helpers["metrics"]
    tier_summary = helpers["tier_summary"]
    top_topics = helpers["top_topics"]
    _ring_arc_path = helpers["ring_arc_path"]
    _wrap_topic_name = helpers["wrap_topic_name"]
    _truncate = helpers["truncate"]
    _logo = helpers["logo"]
    _doc = helpers["doc"]
    TIER_ORDER = helpers["TIER_ORDER"]
    TIER_COLORS = helpers["TIER_COLORS"]
    TIER_ALT_COLORS = helpers["TIER_ALT_COLORS"]

    W, H = 1600, 560
    BG, CARD, BORDER = "#0A0F1F", "#10172C", "#1F2A47"
    CREAM, MUTED_M, DIM = "#E8EEF9", "#8D9AB8", "#5B6786"
    TIER_SHORT = {"advanced": "adv", "intermediate": "int", "fundamental": "fun"}
    TIER_END_COLORS = {"advanced": "#FAC1E0", "intermediate": "#D5CBFD", "fundamental": "#91EEFA"}
    RING_RADII = {
        "advanced": (194.0, 164.0),
        "intermediate": (156.0, 126.0),
        "fundamental": (118.0, 88.0),
    }
    CX, CY = 740.0, 322.0
    username = str((entry or {}).get("username") or "prathamkashyap")

    topics = _normalize_topics(_metrics(entry))
    all_entries = [(tier, topic) for tier in TIER_ORDER for topic in topics.get(tier, [])]
    total = sum(topic["count"] for _, topic in all_entries)

    if total <= 0:
        body = [
            '<rect width="1600" height="560" rx="18" fill="%s"/>' % BG,
            '<rect x=".5" y=".5" width="1599" height="559" rx="18" fill="none" stroke="%s"/>' % BORDER,
            _logo("leetcode", 40, 30, 26.4, CREAM),
            '<text x="76" y="52" font-size="25" font-weight="700" fill="%s">Topic &amp; Skill Mastery</text>' % CREAM,
            '<text x="77" y="74" font-size="11" fill="%s" class="mono">LeetCode · @%s</text>' % (MUTED_M, escape(username)),
            '<text x="40" y="280" font-size="28" fill="%s">Topic data unavailable</text>' % MUTED_M,
            '<text x="40" y="310" font-size="12" fill="%s">This run returned no tag problem counts.</text>' % MUTED_M,
            '<text x="40" y="334" font-size="12" fill="%s">No stale or fabricated topics are shown.</text>' % MUTED_M,
        ]
        return W, H, _doc(W, H, "Topic and skill mastery", "LeetCode topic data unavailable.", body, width_attr="100%", height_attr="", font_family="Helvetica, Arial, sans-serif")

    summary = tier_summary(topics)
    total_topics = sum(summary[t]["topics"] for t in TIER_ORDER)
    style = """<style>
text{font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Inter,Helvetica,Arial,sans-serif}
.mono{font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace}
.seg path{transition:opacity .18s ease,transform .18s ease;transform-origin:740px 322px;cursor:pointer}
.lbl{opacity:0;transition:opacity .15s ease;pointer-events:none}
.def{transition:opacity .15s ease;pointer-events:none}
.rings:hover .seg path{opacity:.18}
.rings .seg:hover path{opacity:1;transform:scale(1.03)}
.rings .seg:hover .lbl{opacity:1}
.rings:hover .def{opacity:0}
svg:has(.card-adv:hover) .seg:not(.adv) path,svg:has(.card-int:hover) .seg:not(.int) path,svg:has(.card-fun:hover) .seg:not(.fun) path{opacity:.15}
svg:has(.card-adv:hover) .def,svg:has(.card-int:hover) .def,svg:has(.card-fun:hover) .def{opacity:0}
svg:has(.card-adv:hover) .tl-adv,svg:has(.card-int:hover) .tl-int,svg:has(.card-fun:hover) .tl-fun{opacity:1}
svg:has(.lb-adv:hover) .seg:not(.adv) path,svg:has(.lb-int:hover) .seg:not(.int) path,svg:has(.lb-fun:hover) .seg:not(.fun) path{opacity:.15}
.card rect.bgc,.row rect.hl{transition:fill .15s ease,stroke .15s ease}
.card:hover rect.bgc{fill:#141D38}
.card-adv:hover rect.bgc{stroke:#F472B6}.card-int:hover rect.bgc{stroke:#A78BFA}.card-fun:hover rect.bgc{stroke:#22D3EE}
.row rect.hl{fill:transparent}.row:hover rect.hl{fill:#16203D}
@keyframes rise{from{opacity:0;transform:scale(.94)}to{opacity:1;transform:scale(1)}}
.rings{animation:rise .8s ease-out both;transform-origin:740px 322px}
@media (prefers-reduced-motion:reduce){.rings{animation:none}}
</style>"""
    defs = style + """
<defs>
<linearGradient id="stripe" x1="0" x2="1"><stop offset="0" stop-color="#22D3EE"/><stop offset=".5" stop-color="#A78BFA"/><stop offset="1" stop-color="#F472B6"/></linearGradient>
<radialGradient id="halo" cx=".5" cy=".5" r=".5"><stop offset="0" stop-color="#3B4CCA" stop-opacity=".22"/><stop offset="1" stop-color="#3B4CCA" stop-opacity="0"/></radialGradient>
<radialGradient id="core" cx=".5" cy=".4" r=".6"><stop offset="0" stop-color="#18213F"/><stop offset="1" stop-color="#0D1326"/></radialGradient>
<pattern id="dots" width="22" height="22" patternUnits="userSpaceOnUse"><circle cx="1" cy="1" r="1" fill="#1A2440"/></pattern>
</defs>"""

    body = [
        '<rect width="1600" height="560" rx="18" fill="%s"/>' % BG,
        '<rect width="1600" height="560" rx="18" fill="url(#dots)" opacity=".7"/>',
        '<circle cx="740" cy="322" r="280" fill="url(#halo)"/>',
        '<rect x="0" y="0" width="1600" height="4" fill="url(#stripe)"/>',
        '<rect x=".5" y=".5" width="1599" height="559" rx="18" fill="none" stroke="%s"/>' % BORDER,
        _logo("leetcode", 40, 30, 26.4, CREAM),
        '<text x="76" y="52" font-size="25" font-weight="700" fill="%s">Topic &amp; Skill Mastery</text>' % CREAM,
        '<text x="77" y="74" font-size="11" fill="%s" class="mono">LeetCode · @%s</text>' % (MUTED_M, escape(username)),
    ]

    pills = (
        ("3", "difficulty tiers"),
        (str(total_topics), "topics practised"),
        ("{:,}".format(total), "skill points"),
    )
    px_right = 1560.0
    for val_txt, lbl_txt in pills:
        pw = round(32.0 + len(val_txt) * 9.0 + 7.0 + len(lbl_txt) * 6.0, 1)
        px = round(px_right - pw, 1)
        body.append('<rect x="%.1f" y="32" width="%.1f" height="34" rx="17" fill="%s" stroke="%s"/><text x="%.1f" y="54" font-size="15" font-weight="700" fill="%s">%s<tspan dx="7" font-size="11" font-weight="500" fill="%s">%s</tspan></text>' % (
            px, pw, CARD, BORDER, px + 16.0, CREAM, escape(val_txt), MUTED_M, escape(lbl_txt),
        ))
        px_right = px - 10.0

    body.append('<line x1="40" y1="96" x2="1560" y2="96" stroke="%s"/>' % BORDER)

    for idx, tier in enumerate(TIER_ORDER):
        short = TIER_SHORT[tier]
        color = TIER_COLORS[tier]
        end_col = TIER_END_COLORS[tier]
        info = summary[tier]
        entries = topics.get(tier, [])
        card_y = 116 + idx * 140
        tier_total = info["total"]
        n_topics = info["topics"]
        tier_pct = 100.0 * tier_total / total if total else 0.0
        avg_pts = (tier_total / n_topics) if n_topics else 0.0

        body.append('<g class="card card-%s"><rect class="bgc" x="40" y="%d" width="400" height="128" rx="14" fill="%s" stroke="%s"/>' % (short, card_y, CARD, BORDER))
        body.append('<rect x="40" y="%d" width="3" height="92" rx="1.5" fill="%s"/>' % (card_y + 18, color))
        body.append('<text x="62" y="%d" font-size="10.5" font-weight="700" fill="%s" letter-spacing="2">%s</text>' % (card_y + 28, color, tier.upper()))
        body.append('<text x="420" y="%d" font-size="11" fill="%s" text-anchor="end">%.1f%% of total</text>' % (card_y + 28, MUTED_M, tier_pct))
        body.append('<text x="62" y="%d" font-size="34" font-weight="800" fill="%s">%s<tspan dx="10" font-size="11.5" font-weight="500" fill="%s">points · %d topics · avg %.1f</tspan></text>' % (
            card_y + 66, CREAM, "{:,}".format(tier_total), MUTED_M, n_topics, avg_pts,
        ))
        if info["top"]:
            top_name = escape(_truncate(info["top"]["name"], 24))
            top_count = info["top"]["count"]
            top_tier_pct = round(100.0 * top_count / tier_total) if tier_total else 0
            body.append('<text x="62" y="%d" font-size="11" fill="%s">Top skill<tspan dx="6" fill="%s" font-weight="600">%s</tspan><tspan dx="6" fill="%s" font-weight="700">%s</tspan><tspan dx="4" fill="%s">(%d%% of tier)</tspan></text>' % (
                card_y + 89, MUTED_M, CREAM, top_name, color, "{:,}".format(top_count), DIM, top_tier_pct,
            ))
        else:
            body.append('<text x="62" y="%d" font-size="11" fill="%s">No topics recorded</text>' % (card_y + 89, MUTED_M))

        nonzero = [t for t in entries if t["count"] > 0]
        if nonzero and tier_total > 0:
            n_bars = len(nonzero)
            usable = max(10.0, 358.0 - max(0, n_bars - 1) * 1.5)
            cursor = 62.0
            for bar_idx, topic in enumerate(nonzero):
                w = max(1.20, usable * topic["count"] / tier_total)
                t_ratio = (bar_idx / max(1, n_bars - 1)) if n_bars > 1 else 0.0
                bar_col = _lerp_hex(color, end_col, min(1.0, t_ratio * 1.15))
                body.append('<rect x="%.2f" y="%d" width="%.2f" height="9" rx="2" fill="%s"><title>%s: %s</title></rect>' % (
                    cursor, card_y + 102, w, bar_col, escape(topic["name"]), "{:,}".format(topic["count"]),
                ))
                cursor += w + 1.5
        body.append("</g>")

    body.append('<g class="rings">')
    body.append('<circle cx="740" cy="322" r="204" fill="none" stroke="%s" stroke-dasharray="2 6"/>' % BORDER)
    body.append('<circle cx="740" cy="322" r="80" fill="url(#core)" stroke="%s" pointer-events="none"/>' % BORDER)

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
            title_txt = "%s · %s: %s points" % (tier.title(), topic["name"], "{:,}".format(topic["count"]))
            body.append('<g class="seg %s"><path d="%s" fill="%s"><title>%s</title></path>' % (
                short, path_d, fill, escape(title_txt),
            ))
            lines = _wrap_topic_name(topic["name"])
            body.append('<g class="lbl">')
            if len(lines) == 2:
                body.append('<text x="740" y="282" font-size="10" font-weight="700" fill="%s" text-anchor="middle" letter-spacing="2">%s · #%d</text>' % (TIER_COLORS[tier], tier.upper(), rank_num))
                body.append('<text x="740" y="304" font-size="13" font-weight="700" fill="%s" text-anchor="middle">%s</text>' % (CREAM, escape(lines[0])))
                body.append('<text x="740" y="320" font-size="13" font-weight="700" fill="%s" text-anchor="middle">%s</text>' % (CREAM, escape(lines[1])))
                body.append('<text x="740" y="354" font-size="32" font-weight="800" fill="%s" text-anchor="middle">%s</text>' % (CREAM, "{:,}".format(topic["count"])))
                body.append('<text x="740" y="374" font-size="10.5" fill="%s" text-anchor="middle">points · %.1f%% of tier</text>' % (MUTED_M, tier_pct))
            else:
                body.append('<text x="740" y="288" font-size="10" font-weight="700" fill="%s" text-anchor="middle" letter-spacing="2">%s · #%d</text>' % (TIER_COLORS[tier], tier.upper(), rank_num))
                body.append('<text x="740" y="312" font-size="13" font-weight="700" fill="%s" text-anchor="middle">%s</text>' % (CREAM, escape(lines[0])))
                body.append('<text x="740" y="350" font-size="34" font-weight="800" fill="%s" text-anchor="middle">%s</text>' % (CREAM, "{:,}".format(topic["count"])))
                body.append('<text x="740" y="370" font-size="10.5" fill="%s" text-anchor="middle">points · %.1f%% of tier</text>' % (MUTED_M, tier_pct))
            body.append("</g></g>")

    body.append(
        '<g class="def">'
        '<text x="740" y="328" font-size="38" font-weight="800" fill="%s" text-anchor="middle">%s</text>'
        '<text x="740" y="350" font-size="10" fill="%s" text-anchor="middle" letter-spacing="2">SKILL POINTS</text>'
        '<text x="740" y="290" font-size="10" fill="%s" text-anchor="middle" letter-spacing="1.5">%d TOPICS</text>'
        "</g>" % (CREAM, "{:,}".format(total), MUTED_M, DIM, total_topics)
    )
    for tier in TIER_ORDER:
        short = TIER_SHORT[tier]
        info = summary[tier]
        tier_pct = 100.0 * info["total"] / total if total else 0.0
        body.append(
            '<g class="lbl tl-%s">'
            '<text x="740" y="296" font-size="10" font-weight="700" fill="%s" text-anchor="middle" letter-spacing="2">%s</text>'
            '<text x="740" y="334" font-size="36" font-weight="800" fill="%s" text-anchor="middle">%s</text>'
            '<text x="740" y="356" font-size="10.5" fill="%s" text-anchor="middle">%d topics · %.1f%%</text>'
            "</g>" % (short, TIER_COLORS[tier], tier.upper(), CREAM, "{:,}".format(info["total"]), MUTED_M, info["topics"], tier_pct)
        )
    body.append("</g>")

    for lx, tier in ((600, "fundamental"), (705, "intermediate"), (810, "advanced")):
        body.append('<circle cx="%d" cy="538" r="4.5" fill="%s"/><text x="%d" y="542" font-size="11" fill="%s">%s</text>' % (
            lx, TIER_COLORS[tier], lx + 10, MUTED_M, tier.title(),
        ))
    body.append('<text x="740" y="56" font-size="10" fill="%s" text-anchor="middle" letter-spacing="1.5">HOVER A SEGMENT FOR EXACT COUNTS</text>' % DIM)

    ranked10 = top_topics(topics, limit=10)
    top10_sum = sum(item["count"] for item in ranked10)
    top10_pct = round(100.0 * top10_sum / total) if total else 0
    max_ranked = ranked10[0]["count"] if ranked10 else 1
    body.append('<text x="1000" y="128" font-size="10.5" font-weight="700" fill="%s" letter-spacing="2">TOP 10 TOPICS</text>' % MUTED_M)
    body.append('<text x="1280" y="128" font-size="10.5" fill="%s" text-anchor="end">%d%% of all points</text>' % (DIM, top10_pct))

    for idx, item in enumerate(ranked10):
        ry = 144.0 + idx * 38.5
        short = TIER_SHORT[item["tier"]]
        col = TIER_COLORS[item["tier"]]
        bar_w = 252.0 * item["count"] / max_ranked if max_ranked else 0.0
        item_pct = 100.0 * item["count"] / total if total else 0.0
        body.append(
            '<g class="row lb-%s">'
            '<rect class="hl" x="990" y="%.1f" width="300" height="36" rx="8"/>'
            '<text x="1000" y="%.1f" font-size="11" font-weight="700" fill="%s" class="mono">%02d</text>'
            '<text x="1028" y="%.1f" font-size="13" font-weight="600" fill="%s">%s</text>'
            '<text x="1280" y="%.1f" font-size="13" font-weight="700" fill="%s" text-anchor="end">%s</text>'
            '<rect x="1028" y="%.1f" width="252" height="4" rx="2" fill="#1A2342"/>'
            '<rect x="1028" y="%.1f" width="%.1f" height="4" rx="2" fill="%s"/>'
            '<title>%s · %s · %s points (%.1f%% of all)</title>'
            "</g>"
            % (
                short, ry,
                ry + 17.0, DIM, idx + 1,
                ry + 17.0, CREAM, escape(_truncate(item["name"], 22)),
                ry + 17.0, col, "{:,}".format(item["count"]),
                ry + 25.0,
                ry + 25.0, bar_w, col,
                escape(item["name"]), item["tier"].title(), "{:,}".format(item["count"]), item_pct,
            )
        )

    body.append('<rect x="1320" y="116" width="240" height="408" rx="14" fill="%s" stroke="%s"/>' % (CARD, BORDER))
    body.append('<text x="1340" y="144" font-size="10.5" font-weight="700" fill="%s" letter-spacing="2">INSIGHTS</text>' % MUTED_M)

    fun_total = summary["fundamental"]["total"]
    int_total = summary["intermediate"]["total"]
    adv_total = summary["advanced"]["total"]
    w_fun = round(194.0 * fun_total / total, 1)
    w_int = round(194.0 * int_total / total, 1)
    w_adv = round(194.0 - w_fun - w_int, 1)
    x_int = round(1340.0 + w_fun + 2.0, 1)
    x_adv = round(x_int + w_int + 2.0, 1)
    body.append('<rect x="1340.0" y="158" width="%.1f" height="10" rx="3" fill="#22D3EE"><title>Fundamental: %s (%.1f%%)</title></rect>' % (w_fun, "{:,}".format(fun_total), 100.0 * fun_total / total))
    body.append('<rect x="%.1f" y="158" width="%.1f" height="10" rx="3" fill="#A78BFA"><title>Intermediate: %s (%.1f%%)</title></rect>' % (x_int, w_int, "{:,}".format(int_total), 100.0 * int_total / total))
    body.append('<rect x="%.1f" y="158" width="%.1f" height="10" rx="3" fill="#F472B6"><title>Advanced: %s (%.1f%%)</title></rect>' % (x_adv, w_adv, "{:,}".format(adv_total), 100.0 * adv_total / total))
    body.append('<text x="1340" y="186" font-size="10.5" fill="%s"><tspan fill="#22D3EE">%.0f%%</tspan> · <tspan fill="#A78BFA">%.0f%%</tspan> · <tspan fill="#F472B6">%.0f%%</tspan> tier split</text>' % (
        MUTED_M, 100.0 * fun_total / total, 100.0 * int_total / total, 100.0 * adv_total / total,
    ))

    ge20 = sum(1 for _, t in all_entries if t["count"] >= 20)
    top5_pct = round(100.0 * sum(item["count"] for item in ranked10[:5]) / total) if total else 0
    adv_10plus = sum(1 for t in topics.get("advanced", []) if t["count"] >= 10)
    adv_n = summary["advanced"]["topics"]
    top1_pct = 100.0 * ranked10[0]["count"] / total if ranked10 and total else 0.0
    top1_name = _truncate(ranked10[0]["name"], 12) if ranked10 else "Top skill"

    insight_rows = (
        (222, str(ge20), "topics with 20+ points"),
        (264, "%d%%" % top5_pct, "held by top 5 topics"),
        (306, "%d/%d" % (adv_10plus, adv_n), "advanced topics at 10+"),
        (348, "%.1f%%" % top1_pct, "%s share of all" % top1_name),
    )
    for iy, val_txt, lbl_txt in insight_rows:
        body.append('<text x="1340" y="%d" font-size="20" font-weight="800" fill="%s">%s</text><text x="1540" y="%d" font-size="11" fill="%s" text-anchor="end">%s</text>' % (
            iy, CREAM, escape(val_txt), iy, MUTED_M, escape(lbl_txt),
        ))
        body.append('<line x1="1340" y1="%d" x2="1540" y2="%d" stroke="%s"/>' % (iy + 14, iy + 14, BORDER))

    body.append('<text x="1340" y="398" font-size="10.5" font-weight="700" fill="#F472B6" letter-spacing="2">GROWTH EDGE</text>')
    body.append('<text x="1340" y="415" font-size="10" fill="%s">advanced topics with 1–2 points</text>' % DIM)
    growth_edge = [t["name"] for t in topics.get("advanced", []) if 1 <= t["count"] <= 2]
    gx, gy = 1340.0, 428.0
    for name in growth_edge:
        pw = round(len(name) * 6.1 + 18.0, 1)
        if gx + pw > 1545.0 and gx > 1340.0:
            gx = 1340.0
            gy += 28.0
        if gy > 492.0:
            break
        body.append('<rect x="%.1f" y="%.1f" width="%.1f" height="22" rx="11" fill="none" stroke="#F472B6" stroke-opacity=".55"/><text x="%.1f" y="%.1f" font-size="10.5" fill="#FBCFE8">%s</text>' % (
            gx, gy, pw, gx + 9.0, gy + 15.0, escape(name),
        ))
        gx += pw + 6.0

    body.append('<text x="1560" y="542" font-size="10" fill="%s" text-anchor="end">counts are topic associations, not unique problems</text>' % DIM)

    desc = (
        "LeetCode topic mastery for @%s: %s topic-tagged solves across %d topics. "
        "Fundamental %s (%d topics), Intermediate %s (%d topics), Advanced %s (%d topics). Hover a ring segment for exact counts."
        % (
            username, "{:,}".format(total), total_topics,
            "{:,}".format(fun_total), summary["fundamental"]["topics"],
            "{:,}".format(int_total), summary["intermediate"]["topics"],
            "{:,}".format(adv_total), summary["advanced"]["topics"],
        )
    )
    return W, H, _doc(W, H, "Topic and skill mastery", desc, body, defs, width_attr="100%", height_attr="", font_family="Helvetica, Arial, sans-serif")
