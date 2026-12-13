"""
Main external statistics fetcher and report generator.

Orchestrates profile discovery, platform-specific statistics retrieval,
snapshot fallbacks, and generated JSON and Markdown documentation.
"""

import json
import re
from pathlib import Path
from typing import Dict, List, Any, Optional
from datetime import datetime, timezone

from .freshness import classify_freshness
from .models import PlatformStats, RetrievalStatus
from .discovery import get_profile_info
from .snapshot_loader import get_snapshot_stats
from .badge_generator import generate_all_badges


# Platform provider mapping
from . import codeforces, leetcode, codechef, hackerearth, hackerrank, geeksforgeeks, atcoder, cses

PROVIDERS = {
    "codeforces": codeforces.fetch_codeforces_stats,
    "leetcode": leetcode.fetch_leetcode_stats,
    "codechef": codechef.fetch_codechef_stats,
    "hackerearth": hackerearth.fetch_hackerearth_stats,
    "hackerrank": hackerrank.fetch_hackerrank_stats,
    "geeksforgeeks": geeksforgeeks.fetch_geeksforgeeks_stats,
    "atcoder": atcoder.fetch_atcoder_stats,
    "cses": cses.fetch_cses_stats,
}

EXTERNAL_STATS_START = "<!-- START_EXTERNAL_STATS -->"
EXTERNAL_STATS_END = "<!-- END_EXTERNAL_STATS -->"


def _utc_now(now: Optional[datetime] = None) -> datetime:
    moment = now or datetime.now(timezone.utc)
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc)


def has_usable_results(results: List[PlatformStats]) -> bool:
    """True when at least one platform produced usable data (live or snapshot)."""
    return any(
        stats.metrics
        and stats.status in (RetrievalStatus.SUCCESS, RetrievalStatus.PARTIAL)
        for stats in results
    )


def _status_label(status: RetrievalStatus) -> str:
    return "`%s`" % getattr(status, "value", status)


def _source_label(source_type: str) -> str:
    return "`live`" if source_type == "live" else "`snapshot`"


def fetch_all_external_stats(repo_root: Path) -> List[PlatformStats]:
    """
    Fetch statistics for all configured platforms discovered in repository.

    Args:
        repo_root: Path to the repository root

    Returns:
        List of PlatformStats for all platforms

    Note:
        Each platform is fetched independently. Failure of one platform does not
        prevent other platforms from being fetched. Partial success is acceptable.
    """
    profile_info = get_profile_info(repo_root)
    results = []

    # Desired order for canonical output
    platform_order = ["leetcode", "codeforces", "codechef", "hackerrank", "hackerearth", "geeksforgeeks"]

    # Sort discovered platforms to match canonical order, followed by any others
    ordered_keys = [p for p in platform_order if p in profile_info] + [p for p in profile_info if p not in platform_order]

    for platform in ordered_keys:
        info = profile_info[platform]
        username = info["username"]
        profile_url = info["profile_url"]

        provider = PROVIDERS.get(platform)

        if provider is None:
            results.append(
                PlatformStats(
                    platform=platform.capitalize(),
                    username=username,
                    profile_url=profile_url,
                    status=RetrievalStatus.UNCONFIGURED,
                    error=f"No provider available for {platform}",
                    source="none",
                )
            )
            continue

        try:
            stats = provider(username, profile_url)

            # If live retrieval failed or was unavailable, try snapshot fallback
            if stats.status in [RetrievalStatus.UNAVAILABLE, RetrievalStatus.FAILED]:
                snapshot_stats = get_snapshot_stats(platform, username, profile_url)
                if snapshot_stats:
                    results.append(snapshot_stats)
                else:
                    results.append(stats)
            else:
                # Live retrieval succeeded or was partial.
                # Strictly isolate live metrics: never merge snapshot data into a live record.
                results.append(stats)

        except Exception as e:
            # If provider threw uncaught exception, attempt snapshot fallback
            # This ensures one platform's failure doesn't stop others
            snapshot_stats = get_snapshot_stats(platform, username, profile_url)
            if snapshot_stats:
                results.append(snapshot_stats)
            else:
                results.append(
                    PlatformStats(
                        platform=platform.capitalize(),
                        username=username,
                        profile_url=profile_url,
                        status=RetrievalStatus.FAILED,
                        error=f"Provider error: {str(e)}",
                        source="provider",
                    )
                )

    return results


def generate_external_stats_json(results: List[PlatformStats], output_path: Path):
    """
    Generate external-stats.json from platform statistics.
    """
    data = [stats.to_dict() for stats in results]
    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2)


def generate_external_stats_markdown(
    results: List[PlatformStats],
    output_path: Path,
    now: Optional[datetime] = None,
):
    """
    Generate rich external-stats.md from platform statistics.

    The generated-at time describes this report; each platform's last-verified
    time remains its own retrieval or snapshot timestamp.
    """
    run_time = _utc_now(now).isoformat()
    lines = [
        "# External Platform Profile Statistics",
        "",
        "<!--",
        "This file is automatically generated by scripts/external_stats.py.",
        "Do not edit this file manually.",
        "To update external statistics, run: python scripts/external_stats.py",
        f"Generated at (workflow/report time): {run_time}",
        "-->",
        "",
        "Statistics from external competitive programming and algorithmic practice platforms.",
        "Retrieval status, source type, freshness and last-verified time are reported per platform.",
        "",
        "> [!NOTE]",
        "> External statistics reflect platform-specific activity and are maintained independently from the repository's local solution files.",
        "> Solved counts are reported individually per platform and are not aggregated into a misleading total.",
        "> The report timestamp above is not a platform retrieval timestamp.",
        "",
        "---",
        "",
        "## Platform Summary",
        "",
        "| Platform | Handle | Status | Source | Freshness | Last verified | Key Highlights |",
        "| :--- | :--- | :---: | :---: | :---: | :--- | :--- |",
    ]

    for s in results:
        lines.append(
            f"| **[{s.platform}]({s.profile_url})** | `{s.username}` | "
            f"{_status_label(s.status)} | {_source_label(s.source_type)} | "
            f"`{s.freshness(now=now)}` | `{s.retrieved_at or '—'}` | "
            f"{_format_platform_highlights(s.platform, s.metrics)} |"
        )

    lines.extend([
        "",
        "---",
        "",
        "## Detailed Platform Profiles",
        "",
    ])

    for s in results:
        if s.status in [RetrievalStatus.SUCCESS, RetrievalStatus.PARTIAL]:
            lines.extend(_format_platform_detail_section(s, now=now))

    # Unavailable or Failed
    unsuccessful = [s for s in results if s.status in [RetrievalStatus.UNAVAILABLE, RetrievalStatus.FAILED, RetrievalStatus.UNCONFIGURED]]
    if unsuccessful:
        lines.extend([
            "---",
            "",
            "## Unavailable or Unconfigured Platforms",
            "",
        ])
        for s in unsuccessful:
            lines.append(f"- **{s.platform}**: {s.error or 'No public metrics accessible'}")
        lines.append("")

    lines.extend([
        "---",
        "",
        "## Methodology & Data Philosophy",
        "",
        "- **Public Structured Data First**: We query official APIs, public GraphQL endpoints (`leetcode.com/graphql`), and REST APIs (`hackerrank.com/rest/hackers/`) rather than fragile text scraping.",
        "- **Semantic Verification**: Star ratings, percentiles, solved categories, and ranks are mapped directly to their actual schema definitions.",
        "- **Live vs Snapshot Transparency**: Live data is queried directly; verified screenshots are used as immutable baseline snapshots when live endpoints are shielded.",
        "- **No Misleading Solved Sums**: Problem overlaps between platforms prevent calculating a mathematically sound single 'total unique solved' number; platform numbers are kept distinct and verifiable.",
        "- **Repository Separation**: Local repository file statistics (file counts, lines of code, test passes) are tracked separately in [stats.md](stats.md).",
        "",
    ])

    with open(output_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))


def _format_platform_highlights(platform: str, m: Dict[str, Any]) -> str:
    """Return a concise highlight string for the summary table."""
    p = platform.lower()
    if p == "leetcode":
        solved = m.get("solved", "—")
        acc = f"{m['acceptance_rate']}% AC" if "acceptance_rate" in m else ""
        streak = f"{m['streak_days']}d streak" if "streak_days" in m else ""
        parts = [f"**{solved}** solved", acc, streak]
        return ", ".join([p for p in parts if p])
    elif p == "codeforces":
        rating = m.get("rating", "—")
        rank = m.get("rank", "")
        solved = f"{m['solved']} solved" if "solved" in m else ""
        return f"Rating **{rating}** ({rank}), {solved}"
    elif p == "codechef":
        rating = m.get("rating", "—")
        league = m.get("league", "")
        dsa = f"DSA **{m['dsa_rating']}**" if "dsa_rating" in m else ""
        solved = f"{m['solved']} solved" if "solved" in m else ""
        parts = []
        if m.get("diamond_badge"):
            parts.append("Diamond Badge achieved")
        parts.extend([f"Rating **{rating}**", league, dsa, solved])
        return ", ".join([p for p in parts if p])
    elif p == "hackerrank":
        parts = []
        if "problem_solving_stars" in m:
            parts.append(f"Problem Solving **{m['problem_solving_stars']}★**")
        if "total_stars" in m:
            parts.append(f"**{m['total_stars']}** total stars")
        if "total_challenges_solved" in m:
            parts.append(f"**{m['total_challenges_solved']}** solved")
        return ", ".join(parts) if parts else "Public REST API"
    elif p == "hackerearth":
        parts = []
        if "points" in m:
            pts_val = f"{m['points']:,}" if isinstance(m['points'], int) else f"{m['points']}"
            parts.append(f"**{pts_val}** pts")
        if "solved" in m:
            parts.append(f"**{m['solved']}** solved")
        if "basic_programming_rank" in m:
            parts.append(f"BP #{m['basic_programming_rank']}")
        return ", ".join(parts) if parts else "Public Profile"
    elif p == "geeksforgeeks":
        score = f"Score **{m.get('coding_score', '—')}**"
        solved = f"**{m.get('solved', '—')}** solved"
        streak = f"{m.get('longest_streak_days', '—')}d streak" if "longest_streak_days" in m else ""
        return f"{score}, {solved}, {streak}"
    return "Active Profile"


def _format_platform_detail_section(
    s: PlatformStats, now: Optional[datetime] = None
) -> List[str]:
    """Generate detailed Markdown section for a specific platform."""
    lines = [
        f"### {s.platform}",
        "",
        f"- **Profile**: [{s.username}]({s.profile_url})",
        f"- **Source**: `{s.source}` (`{s.source_type}`)",
        f"- **Retrieval Method**: `{s.retrieval_method}`",
        f"- **Retrieval Status**: `{getattr(s.status, 'value', s.status)}`",
        f"- **Freshness**: `{s.freshness(now=now)}`",
        f"- **Last Verified**: `{s.retrieved_at or '—'}`",
        "",
    ]

    m = s.metrics
    p = s.platform.lower()

    if p == "leetcode":
        lines.extend([
            "#### Problem Solving Breakdown",
            "",
            "| Category | Solved |",
            "| :--- | :---: |",
            f"| **Easy** | `{m.get('easy', '—')}` |",
            f"| **Medium** | `{m.get('medium', '—')}` |",
            f"| **Hard** | `{m.get('hard', '—')}` |",
            f"| **Total Solved** | **`{m.get('solved', '—')}`** |",
            "",
            "#### Profile Metrics",
            "",
            f"- **Global Rank**: `#{m.get('global_rank', '—'):,}`" if isinstance(m.get('global_rank'), int) else f"- **Global Rank**: `#{m.get('global_rank', '—')}`",
            f"- **Submissions**: `{m.get('submissions', '—')}` ({m.get('ac_submissions', '—')} accepted)",
            f"- **Acceptance Rate**: `{m.get('acceptance_rate', '—')}%`",
            f"- **Current Streak**: `{m.get('streak_days', '—')} days`",
            f"- **Total Active Days**: `{m.get('total_active_days', '—')} days`",
            f"- **Active Badge**: `{m.get('active_badge', '—')}`",
            "",
        ])
        if "languages" in m and m["languages"]:
            lines.extend([
                "#### Language Breakdown",
                "",
                "| Language | Problems Solved |",
                "| :--- | :---: |",
            ])
            for lang, count in m["languages"].items():
                lines.append(f"| {lang} | `{count}` |")
            lines.append("")

        if "badges" in m and m["badges"]:
            lines.extend([
                "#### Earned Badges",
                "",
            ])
            for b in m["badges"]:
                lines.append(f"- {b}")
            lines.append("")

    elif p == "codeforces":
        lines.extend([
            "#### Competitive Rating & Solves",
            "",
            f"- **Current Rating**: `{m.get('rating', '—')}` ({m.get('rank', '—')})",
            f"- **Maximum Rating**: `{m.get('max_rating', '—')}` ({m.get('max_rank', '—')})",
            f"- **Unique Problems Solved**: `{m.get('solved', '—')}`",
            "",
        ])

    elif p == "codechef":
        lines.extend([
            "#### Contest Ratings & Solves",
            "",
            f"- **Current Rating**: `{m.get('rating', '—')}` (★ `{m.get('stars', '—')}` Stars)",
            f"- **Peak Rating**: `{m.get('max_rating', '—')}`",
            f"- **Current League**: `{m.get('league', '—')}`",
            f"- **Global Rank**: `#{m.get('global_rank', '—'):,}`" if isinstance(m.get('global_rank'), int) else f"- **Global Rank**: `#{m.get('global_rank', '—')}`",
            f"- **DSA Monday Rating**: `{m.get('dsa_rating', '—')}` (Rank `#{m.get('dsa_global_rank', '—')}`)",
            f"- **Total Problems Solved**: `{m.get('solved', '—')}`",
        ])
        if m.get("badges"):
            lines.append(f"- **Badges**: {', '.join(m['badges'])}")
        lines.append("")

    elif p == "hackerrank":
        lines.extend([
            "#### Verified Skill Badges",
            "",
            "| Skill Track | Star Level | Solved | Points | Rank |",
            "| :--- | :---: | :---: | :---: | :---: |",
        ])
        badges_dict = m.get("skill_badges", {})
        for name, bdata in badges_dict.items():
            stars_str = f"{'★' * bdata.get('stars', 0)} ({bdata.get('stars', 0)} Stars)" if bdata.get('stars') else "—"
            rank_str = f"#{bdata.get('rank'):,}" if bdata.get('rank') else "—"
            pts_str = f"{bdata.get('points'):,}" if bdata.get('points') is not None else "—"
            lines.append(f"| **{name}** | {stars_str} | `{bdata.get('solved', '—')}` | {pts_str} | {rank_str} |")
        lines.extend([
            "",
            f"- **Total Stars Earned**: `{m.get('total_stars', '—')}`",
            f"- **Total Challenges Solved**: `{m.get('total_challenges_solved', '—')}`",
            "",
        ])
        if "verified_skills" in m and m["verified_skills"]:
            lines.extend([
                "#### Verified Skills",
                "",
                ", ".join([f"`{sk}`" for sk in m["verified_skills"]]),
                "",
            ])

    elif p == "hackerearth":
        he_lines = [
            "#### Competitive Practice & Rankings",
            "",
            f"- **Total Points**: `{m.get('points', '—'):,}`" if isinstance(m.get('points'), int) else f"- **Total Points**: `{m.get('points', '—')}`",
            f"- **Problems Solved**: `{m.get('solved', '—')}`",
            f"- **Solutions Submitted**: `{m.get('submissions', '—')}`",
        ]
        if "basic_programming_rank" in m:
            he_lines.append(f"- **Basic Programming Rank**: `#{m['basic_programming_rank']}`")
        if "algorithms_rank" in m:
            he_lines.append(f"- **Algorithms Rank**: `#{m['algorithms_rank']}`")
        if "top_percentiles" in m and m["top_percentiles"]:
            he_lines.append(f"- **Top Percentiles**: {', '.join(m['top_percentiles'])}")
        he_lines.append("")

        if "badges" in m and m["badges"]:
            he_lines.extend([
                "#### Badges & Achievements",
                "",
            ])
            for b in m["badges"]:
                he_lines.append(f"- {b}")
            he_lines.append("")

        streak_parts = []
        if "practice_streak_days" in m:
            streak_parts.append(f"Practice Streak: `{m['practice_streak_days']} days`")
        if "daily_streak_days" in m:
            streak_parts.append(f"Daily Streak: `{m['daily_streak_days']} days`")
        if streak_parts:
            he_lines.extend([
                "#### Streaks",
                "",
                f"- {', '.join(streak_parts)}",
                "",
            ])
        lines.extend(he_lines)

    elif p == "geeksforgeeks":
        lines.extend([
            "#### Problem Solving & Practice",
            "",
            f"- **Coding Score**: `{m.get('coding_score', '—')}`",
            f"- **Total Problems Solved**: `{m.get('solved', '—')}`",
            f"- **POTDs Solved / Streak**: `{m.get('potd_solved', '—')}` ({m.get('longest_streak_days', '—')} day longest streak)",
            f"- **Current Year Submissions (2026)**: `{m.get('submissions_2026', '—')}` ({m.get('active_days_2026', '—')} active days)",
            "",
            "#### Difficulty Breakdown",
            "",
            "| Difficulty | Solved |",
            "| :--- | :---: |",
            f"| **Basic** | `{m.get('basic_solved', '—')}` |",
            f"| **Easy** | `{m.get('easy_solved', '—')}` |",
            f"| **Medium** | `{m.get('medium_solved', '—')}` |",
            f"| **Hard** | `{m.get('hard_solved', '—')}` |",
            "",
        ])

    else:
        for k, v in m.items():
            lines.append(f"- **{k}**: {v}")
        lines.append("")

    return lines


def _compact_metrics(s: PlatformStats) -> str:
    """Return a concise metrics string for the README summary."""
    m = s.metrics
    p = s.platform.lower()
    if p == "leetcode":
        return "**%s** solved (%s E / %s M / %s H)" % (
            m.get("solved", "—"), m.get("easy", "—"),
            m.get("medium", "—"), m.get("hard", "—"),
        )
    if p == "codeforces":
        return "Rating **%s** (%s), **%s** solved" % (
            m.get("rating", "—"), m.get("rank", "unrated"), m.get("solved", "—"),
        )
    if p == "codechef":
        return "Rating **%s** (★ %s), **%s** solved" % (
            m.get("rating", "—"), m.get("stars", "—"), m.get("solved", "—"),
        )
    if p == "hackerrank":
        return "**%s** stars, **%s** solved" % (
            m.get("total_stars", "—"), m.get("total_challenges_solved", "—"),
        )
    if p == "hackerearth":
        return "**%s** pts, **%s** solved" % (
            m.get("points", "—"), m.get("solved", "—"),
        )
    if p == "geeksforgeeks":
        return "Score **%s**, **%s** solved" % (
            m.get("coding_score", "—"), m.get("solved", "—"),
        )
    if p == "atcoder":
        return "Rating **%s**" % (m.get("rating", "—"),)
    if m:
        return ", ".join("%s: %s" % (key, value) for key, value in list(m.items())[:3])
    return "—"


def _external_stats_block(
    results: List[PlatformStats], now: Optional[datetime] = None
) -> str:
    """Build the generated README section (no badge images)."""
    lines = [
        EXTERNAL_STATS_START,
        "### External Platform Statistics",
        "",
        "| Platform | Profile | Status | Source | Freshness | Last verified | Key metrics |",
        "| :--- | :--- | :---: | :---: | :---: | :--- | :--- |",
    ]
    for s in results:
        lines.append(
            "| **[%s](%s)** | `@%s` | %s | %s | `%s` | `%s` | %s |"
            % (
                s.platform,
                s.profile_url,
                s.username,
                _status_label(s.status),
                _source_label(s.source_type),
                s.freshness(now=now),
                s.retrieved_at or "—",
                _compact_metrics(s),
            )
        )
    lines.extend(
        [
            "",
            "`fresh` ≤ 48 h · `aging` ≤ 96 h · `stale` > 96 h. Non-live sources are "
            "always shown as `snapshot` with their last verified time.",
            "",
            "Full report: [docs/generated/external-stats.md](docs/generated/external-stats.md).",
            "",
            "> [!NOTE]",
            "> External statistics describe activity on external accounts and are tracked",
            "> separately from the solution files in this repository. Solved totals are",
            "> kept per platform and are not combined into a misleading total.",
            EXTERNAL_STATS_END,
        ]
    )
    return "\n".join(lines)


def _replace_external_stats_section(content: str, block: str) -> str:
    """
    Replace only the marked external-statistics section.

    Exactly one start and one end marker are required. A missing marker is
    accepted only for the known legacy section layout; otherwise nothing is
    overwritten and ValueError is raised.
    """
    start_count = content.count(EXTERNAL_STATS_START)
    end_count = content.count(EXTERNAL_STATS_END)

    if start_count == 1 and end_count == 1:
        before, remainder = content.split(EXTERNAL_STATS_START, 1)
        _, after = remainder.split(EXTERNAL_STATS_END, 1)
        return before + block + after

    if start_count == 0 and end_count == 0:
        legacy = re.compile(
            r"### External Platform Statistics\n.*?(?=\n## Automation)",
            re.DOTALL,
        )
        if legacy.search(content):
            return legacy.sub(block + "\n\n", content, count=1)
        raise ValueError(
            "README is missing the external statistics markers; refusing to guess"
        )

    raise ValueError(
        "README has duplicate or malformed external statistics markers; refusing to overwrite"
    )


def update_readme_external_stats(
    results: List[PlatformStats],
    readme_path: Path,
    badge_paths: Dict[str, str] = None,
    now: Optional[datetime] = None,
):
    """
    Update only the marked External Platform Statistics section in README.md.

    Badges are intentionally not generated here: the canonical badge strip is
    manually authored in the README hero and must appear exactly once.
    ``badge_paths`` is accepted for backward compatibility and ignored.
    """
    if not readme_path.exists():
        return

    content = readme_path.read_text(encoding="utf-8")
    block = _external_stats_block(results, now=now)
    updated = _replace_external_stats_section(content, block)

    if updated != content:
        readme_path.write_text(updated, encoding="utf-8")


def validate_generated_outputs(output_dir: Path) -> Dict[str, Any]:
    """
    Verify that external-statistics outputs exist and are structurally valid.

    Raises ValueError instead of letting a stale or corrupt file be committed.
    """
    output_dir = Path(output_dir)
    json_path = output_dir / "external-stats.json"
    markdown_path = output_dir / "external-stats.md"

    if not json_path.is_file():
        raise ValueError("external-stats.json is missing")
    if not markdown_path.is_file():
        raise ValueError("external-stats.md is missing")

    try:
        data = json.loads(json_path.read_text(encoding="utf-8"))
    except ValueError:
        raise ValueError("external-stats.json is not valid JSON") from None

    if not isinstance(data, list) or not data:
        raise ValueError("external-stats.json is empty or not a list")

    required = (
        "platform", "username", "profile_url", "metrics", "source",
        "source_type", "retrieval_method", "retrieved_at", "status",
    )
    for item in data:
        if not isinstance(item, dict):
            raise ValueError("external-stats.json contains a non-object entry")
        for key in required:
            if key not in item:
                raise ValueError(
                    "external-stats.json entry is missing %s" % key
                )

    return {"platforms": len(data), "json": str(json_path), "markdown": str(markdown_path)}


def main():
    """Main entry point for external statistics generation."""
    import sys

    repo_root = Path(__file__).parent.parent.parent
    output_dir = repo_root / "docs" / "generated"
    output_dir.mkdir(parents=True, exist_ok=True)

    print("Discovering profiles from repository...")
    profile_info = get_profile_info(repo_root)
    print(f"Found {len(profile_info)} configured platform(s):")
    for platform, info in profile_info.items():
        print(f"  - {platform.capitalize()}: {info['username']} ({info['profile_url']})")

    print("\nFetching external statistics from public endpoints...")
    results = fetch_all_external_stats(repo_root)
    run_now = _utc_now()

    print("\nResults:")
    for stats in results:
        status_emoji = {
            RetrievalStatus.SUCCESS: "✓",
            RetrievalStatus.PARTIAL: "◐",
            RetrievalStatus.UNAVAILABLE: "⊘",
            RetrievalStatus.UNCONFIGURED: "?",
            RetrievalStatus.FAILED: "✗",
        }.get(stats.status, "?")

        source_label = f"[{stats.source_type}]"
        print(f"  {status_emoji} {stats.platform} {source_label}: {stats.status.value} (method: {stats.retrieval_method})")
        if stats.error:
            print(f"      Error: {stats.error}")
        if stats.metrics:
            key_summary = {k: v for k, v in list(stats.metrics.items())[:6]}
            print(f"      Sample Metrics: {key_summary}")
        print(
            "      Source: %s | Freshness: %s | Last verified: %s"
            % (
                stats.source_type,
                stats.freshness(now=run_now),
                stats.retrieved_at or "unknown",
            )
        )

    if not has_usable_results(results):
        print(
            "\nNo usable external platform statistics were retrieved. "
            "Existing generated output was left unchanged.",
            file=sys.stderr,
        )
        sys.exit(1)

    # Generate JSON
    json_path = output_dir / "external-stats.json"
    generate_external_stats_json(results, json_path)
    print(f"\nGenerated: {json_path}")

    # Generate Markdown
    md_path = output_dir / "external-stats.md"
    generate_external_stats_markdown(results, md_path, now=run_now)
    print(f"Generated: {md_path}")

    try:
        verified = validate_generated_outputs(output_dir)
        print(f"Verified generated outputs: {verified['platforms']} platform(s)")
    except ValueError as error:
        print(f"Error: {error}", file=sys.stderr)
        sys.exit(1)

    # Generate badges
    print("\nGenerating badges...")
    badge_dir = output_dir / "badges"
    # Load repository stats for repo badge
    repo_stats_path = output_dir / "stats.json"
    repo_stats = {}
    if repo_stats_path.exists():
        with open(repo_stats_path, 'r', encoding='utf-8') as f:
            repo_stats = json.load(f)
    else:
        print("  Warning: stats.json not found, repo badge will be skipped")

    external_stats_dict = [stats.to_dict() for stats in results]
    badge_paths = generate_all_badges(external_stats_dict, repo_stats, badge_dir)
    for badge_name, badge_path in badge_paths.items():
        print(f"  Generated: {badge_path}")

    # Update README (the canonical badge strip is authored separately and is
    # never generated here).
    readme_path = repo_root / "README.md"
    update_readme_external_stats(results, readme_path, badge_paths, now=run_now)
    print(f"Updated README: {readme_path}")

    # Count results by status
    success_count = sum(1 for s in results if s.status == RetrievalStatus.SUCCESS)
    partial_count = sum(1 for s in results if s.status == RetrievalStatus.PARTIAL)
    unavailable_count = sum(1 for s in results if s.status == RetrievalStatus.UNAVAILABLE)
    failed_count = sum(1 for s in results if s.status == RetrievalStatus.FAILED)

    print(f"\nSummary: {success_count} successful, {partial_count} partial, {unavailable_count} unavailable, {failed_count} failed")

    freshness_counts = {}
    for stats in results:
        state = stats.freshness(now=run_now)
        freshness_counts[state] = freshness_counts.get(state, 0) + 1
    print(
        "Freshness: "
        + ", ".join("%s=%d" % item for item in sorted(freshness_counts.items()))
    )

    # Exit with success when at least one platform produced usable data, even
    # if others failed. The workflow summary exposes per-platform statuses.
    print("\nExternal statistics generation complete!")
    sys.exit(0)


if __name__ == "__main__":
    main()
