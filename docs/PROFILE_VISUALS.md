# Profile Visual System

Premium black-and-metallic SVG figures generated from
[`external-stats.json`](generated/external-stats.json). Each asset is standalone
and independent; counts are never combined across platforms.

The visual identity is matte black, graphite surfaces, ivory typography and
champagne-gold accents. Platform colors appear only in small details.

---

## Generated assets

| Asset | Platform | Metrics shown |
| :--- | :--- | :--- |
| [`platforms/leetcode.svg`](generated/platforms/leetcode.svg) | LeetCode | Solved total, Easy/Medium/Hard, acceptance, global rank, streak, active days, language distribution, badge count and active badge |
| [`platforms/codeforces.svg`](generated/platforms/codeforces.svg) | Codeforces | Current and maximum rating, current and maximum rank, problems solved |
| [`platforms/codechef.svg`](generated/platforms/codechef.svg) | CodeChef | Overall rating and maximum, star level, league, global rank, solved, DSA rating and DSA rank, badges |
| [`platforms/hackerrank.svg`](generated/platforms/hackerrank.svg) | HackerRank | Challenges solved, total stars, Problem Solving/C++/Java/Python/SQL stars, solved counts, points, ranks, verified skills |
| [`platforms/hackerearth.svg`](generated/platforms/hackerearth.svg) | HackerEarth | Points, solved, submissions, badge count and earned badges |
| [`platforms/geeksforgeeks.svg`](generated/platforms/geeksforgeeks.svg) | GeeksforGeeks | Coding score, solved total, Basic/Easy/Medium/Hard, active days, streaks, POTD, monthly score, annual submissions |
| [`topic-skill-mastery.svg`](generated/topic-skill-mastery.svg) | LeetCode topics | Three concentric topic rings from `tagProblemCounts`, tier aggregates and top topics |

Every platform asset shows its own username and profile link, retrieval
status, `live` or `snapshot` source type, and the platform's own last-retrieved
or snapshot-verified timestamp. Missing metrics are shown as unavailable, never
as zero.

---

## Topic & Skill Mastery

The chart reads `metrics.topic_problem_counts` from the LeetCode entry:

```json
{
  "advanced": [{"tagName": "Dynamic Programming", "tagSlug": "dynamic-programming", "problemsSolved": 42}],
  "intermediate": [{"tagName": "Hash Table", "tagSlug": "hash-table", "problemsSolved": 55}],
  "fundamental": [{"tagName": "Array", "tagSlug": "array", "problemsSolved": 120}]
}
```

- Inner ring: Fundamental. Middle ring: Intermediate. Outer ring: Advanced.
- Each topic is one segment; angular span is proportional to its
  `problemsSolved` within its tier, with equal gaps between segments.
- The center total is **topic-tagged solves** (associations). A problem can
  belong to several topics, so this is not a unique-problem count.
- Tier aggregates, topic counts, highest-scoring topic per tier, and the global
  top three topics are shown below the chart.
- Every segment carries an SVG `<title>` with tier, topic name and count.
- If the optional topic query fails, the chart shows an explicit unavailable
  state and the core LeetCode statistics remain valid.

---

## Generation

```bash
python3 -m scripts.external_stats.profile_visuals \
  --input docs/generated/external-stats.json \
  --output-dir docs/generated

python3 -m scripts.external_stats.profile_visuals \
  --validate --output-dir docs/generated
```

The existing daily `Update External Stats` workflow runs both commands after
external statistics generation and commits the assets with the generated data.
No separate workflow is used.

---

## Proposed profile README embedding

Do not apply this yet. It is for a later reviewed task in
`prathamkashyap/prathamkashyap` after these assets are merged and publicly
accessible on `main`.

```markdown
### Competitive Programming

**LeetCode**

[![LeetCode profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/leetcode.svg)](https://leetcode.com/u/prathamkashyap/)

**Codeforces**

[![Codeforces profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/codeforces.svg)](https://codeforces.com/profile/prathamkashyap)

**CodeChef**

[![CodeChef profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/codechef.svg)](https://www.codechef.com/users/prathamkashyap)

**HackerRank**

[![HackerRank profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/hackerrank.svg)](https://www.hackerrank.com/profile/prathamkashyap)

**HackerEarth**

[![HackerEarth profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/hackerearth.svg)](https://www.hackerearth.com/@prathamkashyap/)

**GeeksforGeeks**

[![GeeksforGeeks profile figure](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/platforms/geeksforgeeks.svg)](https://www.geeksforgeeks.org/profile/prathamkashyap)

**Topic & Skill Mastery**

[![Topic and skill mastery chart](https://raw.githubusercontent.com/prathamkashyap/competitive-programming/main/docs/generated/topic-skill-mastery.svg)](https://github.com/prathamkashyap/competitive-programming)

---

Figures are generated from [saved platform data](https://github.com/prathamkashyap/competitive-programming/blob/main/docs/generated/external-stats.md) and are not a real-time feed.
```

Each figure is embedded separately. There is deliberately no combined dashboard.

---

## Limitations

- The figures reflect the last saved statistics JSON, so they are as current as
  that file.
- GitHub may strip SVG hyperlinks when rendering through `<img>`; the visible
  link text remains.
- There is no JavaScript validator, so archived `.js` submissions are reported
  as unsupported by the validation system.
- The topic chart depends on LeetCode's public GraphQL response; when it is
  unavailable the chart says so rather than reusing old data.
