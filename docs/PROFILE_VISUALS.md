# Profile Visual System

Platform-native SVG figures generated from
[`external-stats.json`](generated/external-stats.json). Each figure is standalone
and independent; counts are never combined across platforms.

The identity system is deliberately not a single template. Every platform gets a
composition based on its own brand language and data shape, while sharing the
same data correctness and quality bar.

---

## Generated assets

| Asset | Size | Design | Metrics |
| :--- | :--- | :--- | :--- |
| [`platforms/leetcode.svg`](generated/platforms/leetcode.svg) | 720×420 | Warm ink editorial: oversized solved count, difficulty skyline, language ticker, badge seal | Solved, Easy/Medium/Hard, rank, acceptance, streak, active days, languages, badges, active badge |
| [`platforms/codeforces.svg`](generated/platforms/codeforces.svg) | 720×420 | Wide scoreboard banner with a central rank crest in the official rank color and a ghost maximum rating | Current/max rating, current/max rank, solved |
| [`platforms/codechef.svg`](generated/platforms/codechef.svg) | 720×420 | Warm charcoal menu card: overall rating zone and a separate titled amber DSA square | Overall rating/max/stars/league, global rank, solved, DSA rating and rank, badges |
| [`platforms/hackerrank.svg`](generated/platforms/hackerrank.svg) | 720×420 | Green signal board with five golden earned-skill badges | Challenges solved, total stars, five skill badges with stars, solved and rank |
| [`platforms/hackerearth.svg`](generated/platforms/hackerearth.svg) | 720×420 | Indigo achievement vault: points hero, featured Master milestone, prioritized achievements | Points, solved, submissions, badge count, top achievements |
| [`platforms/geeksforgeeks.svg`](generated/platforms/geeksforgeeks.svg) | 720×420 | Light editorial scorecard | Coding score, solved, difficulty distribution, streaks, POTD, monthly and annual activity |
| [`topic-skill-mastery.svg`](generated/topic-skill-mastery.svg) | 1120×660 | Tiered proportional ledger with ranked feature panels | Every LeetCode topic name, count and tier |

The figures contain no status pills, no live/snapshot labels, no printed profile
URLs, no repository identity line and no repeated disclaimers. Handles are
linked. The JSON and Markdown report remain the source of retrieval status,
source type and timestamps.

---

## Platform logos

The six figures and the six platform badges use the brand paths in
[`scripts/external_stats/platform_logos.py`](../scripts/external_stats/platform_logos.py).

- **Source:** [Simple Icons](https://simpleicons.org)
  (`https://github.com/simple-icons/simple-icons`).
- **License:** the icon paths are CC0 1.0 Universal. Platform names and logos
  are trademarks of their respective owners and are used only to identify the
  owner's profiles.
- **Colors:** official brand hex values from Simple Icons metadata. Dark brand
  colors are lightened where necessary for contrast on the matte-black surface.

No third-party icon pack is used without documented origin and license.

---

## Achievement artwork and prioritization

- **Platform logos:** [Simple Icons](https://simpleicons.org) paths and official brand hex values (CC0 icon paths; trademarks belong to each platform). Dark brand colors are lightened for contrast where needed.
- **HackerRank skill icons:** flattened from HackerRank skill-track icon SVGs supplied by the repository owner, stored in `hackerrank_skill_icons.py` with no shared CSS classes. They are HackerRank artwork used only to identify the owner's earned badges.
- **HackerRank earned badges:** the curved-hexagon shell follows the recreated badge artwork supplied by the repository owner, with star counts and labels drawn from the verified `skill_badges` data. They are not official downloaded badge images (no official image URLs are exposed by the public badges endpoint).
- **HackerEarth achievements:** original vector medal representations. Raster badge artwork in the reference directory could not be visually inspected, so no claim is made that a rendered badge reproduces an official image.
- **CodeChef diamond:** the owner-supplied vector diamond is embedded in the DSA feature. Other CodeChef badge files are raster and cannot be embedded in a self-contained SVG; the league asset supplied depicts a five-star league while the profile reports one star, so it is not used.
- **LeetCode badge artwork:** the supplied files are raster GIF/PNG images and cannot be embedded in a self-contained SVG without violating the no-raster rule. The figure keeps its vector badge seal driven by the badge name and count.
- **HackerEarth ranking:** star tracks keep the highest earned level per family, milestones keep the highest from the platform's listing order, and the strongest six are shown. No remainder marker or truncated label is used.
- **Codeforces rank crest:** rank name and official rank color come from the provider data (`newbie` gray, `pupil` green, and so on). No contest history or achieved titles are invented.

## Topic & Skill Mastery

The chart reads `metrics.topic_problem_counts` from the LeetCode entry, which is
retrieved from `matchedUser.tagProblemCounts` through the existing public
GraphQL client.

Format: a tiered proportional ledger.

- Three columns preserve LeetCode's own tiers: Advanced, Intermediate and
  Fundamental.
- Every topic is listed permanently with its rank, exact name and count.
- A stacked strip at the top of each column shows the within-tier composition.
- Each row carries a tinted bar whose length is `count / global maximum`. The
  same denominator is used everywhere, so rows are comparable across tiers.
- Tier aggregate, topic count and highest-scoring topic are shown per tier.
- The global top three associations are listed at the bottom.
- The total is labelled **Topic-tagged solves** with "not unique problems".

### Why not the previous ring

The previous concentric chart subtracted an equal gap from every segment. That
constant subtraction changes the ratio between small and large segments: a
segment with a tiny share loses a much larger fraction of its angle than a large
one. Ring area also grows with radius, which makes cross-tier comparison
visually misleading. The ledger avoids both problems by encoding each count as
a length against a single explicit maximum, with no gaps in the proportional
strip.

Counts are associations, not unique problems. A problem may belong to several
topics, so the tier totals and the center total are sums of associations and are
labelled as such. They are never presented as a unique-problem count.

If the optional topic query fails, the chart shows an explicit unavailable
state. It never reuses stale topics.

---

## Badges

`scripts/external_stats/badge_generator.py` writes one badge per platform plus
the repository badge:

| Badge | Metric |
| :--- | :--- |
| `leetcode-solved.svg` | Solved problems |
| `codeforces-rating.svg` | Current rating |
| `codechef-rating.svg` | Current rating |
| `hackerrank-solved.svg` | Challenges solved |
| `hackerearth-solved.svg` | Problems solved |
| `geeksforgeeks-solved.svg` | Problems solved |
| `repo-solutions.svg` | Manually maintained solution count |

Each platform badge carries that platform's logo and brand-derived accent. The
repository badge is separate and uses no platform logo. Missing metrics render
as `n/a` so the README never references a missing image.

The README hero contains exactly one badge per platform plus the repository
badge. Generated statistics sections contain no badges.

---

## Generation

```bash
python3 -m scripts.external_stats.profile_visuals \
  --input docs/generated/external-stats.json \
  --output-dir docs/generated

python3 -m scripts.external_stats.profile_visuals \
  --validate --output-dir docs/generated
```

The daily `Update External Stats` workflow regenerates figures, badges and the
mastery chart after external statistics retrieval, validates them, and commits
them with the generated data. No separate workflow is used.

---

## Embedding in the profile README

The seven figures are already embedded in this repository's README. For the
separate profile README, use the raw `main` URLs individually:

```markdown
[![LeetCode profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/leetcode.svg)](https://leetcode.com/u/prathamkashyap/)
[![Codeforces profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/codeforces.svg)](https://codeforces.com/profile/prathamkashyap)
[![CodeChef profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/codechef.svg)](https://www.codechef.com/users/prathamkashyap)
[![HackerRank profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/hackerrank.svg)](https://www.hackerrank.com/profile/prathamkashyap)
[![HackerEarth profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/hackerearth.svg)](https://www.hackerearth.com/@prathamkashyap/)
[![GeeksforGeeks profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/geeksforgeeks.svg)](https://www.geeksforgeeks.org/profile/prathamkashyap)
[![Topic and skill mastery chart](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/topic-skill-mastery.svg)](https://github.com/prathamkashyap/competitive-programming)
```

Do not combine them into a single dashboard image.

---

## Limitations

- Figures reflect the last saved statistics JSON.
- The topic chart depends on LeetCode's public GraphQL response and shows an
  explicit unavailable state when it cannot be retrieved.
- Archived JavaScript has no validator and is reported as unsupported by the
  validation system.
- GitHub may strip SVG hyperlinks when rendering through `<img>`; visible
  labels remain.
