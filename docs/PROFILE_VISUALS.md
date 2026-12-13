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
| [`platforms/leetcode.svg`](generated/platforms/leetcode.svg) | 640×430 | Warm ink editorial with a difficulty skyline and language ticker | Solved, Easy/Medium/Hard, rank, acceptance, streak, active days, languages, badges, active badge |
| [`platforms/codeforces.svg`](generated/platforms/codeforces.svg) | 720×350 | Wide scoreboard banner with rank emblem and ghost maximum | Current/max rating, current/max rank, solved |
| [`platforms/codechef.svg`](generated/platforms/codechef.svg) | 600×470 | Warm vertical menu card with a separate DSA diamond | Overall rating/max/stars/league, global rank, solved, DSA rating and rank, badges |
| [`platforms/hackerrank.svg`](generated/platforms/hackerrank.svg) | 680×410 | Green signal board with hexagon geometry | Challenges solved, stars, five skill tracks with stars/solved/ranks |
| [`platforms/hackerearth.svg`](generated/platforms/hackerearth.svg) | 640×430 | Indigo orbital map around a points planet | Points, solved, submissions, badge count, badge list |
| [`platforms/geeksforgeeks.svg`](generated/platforms/geeksforgeeks.svg) | 700×410 | Light editorial scorecard | Coding score, solved, difficulty distribution, streaks, POTD, monthly and annual activity |
| [`topic-skill-mastery.svg`](generated/topic-skill-mastery.svg) | 1120×660 | Ranked proportional ledger grouped by tier | Every LeetCode topic name, count and tier |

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
