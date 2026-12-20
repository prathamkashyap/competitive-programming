# Competitive Programming

> A personal algorithmic workspace, solution archive and submission pipeline.

Solutions, contest templates, theory notes, and the automation that keeps them
organized - built for practice, interviews and long-term recall.

[![LeetCode solved](docs/generated/badges/leetcode-solved.svg)](https://leetcode.com/u/prathamkashyap/)
[![Codeforces rating](docs/generated/badges/codeforces-rating.svg)](https://codeforces.com/profile/prathamkashyap)
[![CodeChef rating](docs/generated/badges/codechef-rating.svg)](https://www.codechef.com/users/prathamkashyap)
[![HackerRank solved](docs/generated/badges/hackerrank-solved.svg)](https://www.hackerrank.com/profile/prathamkashyap)
[![HackerEarth solved](docs/generated/badges/hackerearth-solved.svg)](https://www.hackerearth.com/@prathamkashyap/)
[![GeeksforGeeks solved](docs/generated/badges/geeksforgeeks-solved.svg)](https://www.geeksforgeeks.org/profile/prathamkashyap)
<a href="docs/generated/stats.md"><img src="docs/generated/badges/repo-solutions.svg" alt="Repository solutions" width="100%" /></a>

[Dashboard](docs/dashboard/index.html) · [Submission Import](docs/SUBMISSION_IMPORT.md) · [Validation Ledger](docs/INCREMENTAL_VALIDATION.md) · [Documentation](docs/)

---

## Navigate

| Explore | Reference | Automation |
| :--- | :--- | :--- |
| [Repository overview](#repository-overview) | [Templates](templates/) | [Submission import](docs/SUBMISSION_IMPORT.md) |
| [External statistics](#external-platform-statistics) | [Notes and cheat sheets](notes/) | [Incremental validation](docs/INCREMENTAL_VALIDATION.md) |
| [Repository contents](#repository-contents) | [Algorithmic patterns](patterns/) | [Workflows](#automation-and-workflows) |
| [Solution archive](codeforces/) | [Interview prep](interview/) | [Dashboard](docs/dashboard/index.html) |

---

## Repository Overview

This repository is where I keep the work around competitive programming rather
than only the accepted answers: the solutions themselves, reusable contest
templates, short theory notes, pattern write-ups, interview preparation, and the
tooling that indexes, validates and imports submissions.

Two source populations are deliberately kept separate:

- **The problem library** - manually maintained solutions under the platform
  directories, organized for reading and reuse.
- **The submission archive** - original submitted source imported from the cloud
  into `submissions/` by a reviewed pull request. It is never mixed into the
  manually maintained problem counts.

Counts are generated, not hand-typed. See the
[repository statistics](docs/generated/stats.md),
[problem index](docs/generated/problem-index.md), and
[external platform report](docs/generated/external-stats.md).

---

<!-- START_EXTERNAL_STATS -->
## External Platform Statistics

| Platform | Profile | Status | Source | Last retrieved | Key metrics |
| :--- | :--- | :---: | :---: | :--- | :--- |
| **[LeetCode](https://leetcode.com/u/prathamkashyap)** | `@prathamkashyap` | `success` | `live` | `2026-12-20T21:50:42.569340+00:00` | **605** solved (188 E / 326 M / 91 H) |
| **[Codeforces](https://codeforces.com/profile/prathamkashyap)** | `@prathamkashyap` | `success` | `live` | `2026-12-20T21:50:45.317191+00:00` | Rating **815** (newbie), **491** solved |
| **[CodeChef](https://www.codechef.com/users/prathamkashyap)** | `@prathamkashyap` | `success` | `live` | `2026-12-20T21:50:46.237015+00:00` | Rating **922** (★ 1), **731** solved |
| **[HackerRank](https://www.hackerrank.com/profile/prathamkashyap)** | `@prathamkashyap` | `success` | `live` | `2026-12-20T21:50:46.874299+00:00` | **26** stars, **486** solved |
| **[HackerEarth](https://www.hackerearth.com/@prathamkashyap/)** | `@prathamkashyap` | `success` | `live` | `2026-12-20T21:50:48.783445+00:00` | **8170** pts, **331** solved |
| **[GeeksforGeeks](https://www.geeksforgeeks.org/profile/prathamkashyap)** | `@prathamkashyap` | `success` | `live` | `2026-12-20T21:50:50.263530+00:00` | Score **1029**, **262** solved |

`live` and `snapshot` source types are shown with each platform's own last-retrieved time.

Full report: [docs/generated/external-stats.md](docs/generated/external-stats.md).

> [!NOTE]
> External statistics describe activity on external accounts and are tracked
> separately from the solution files in this repository. Solved totals are
> kept per platform and are not combined into a misleading total.
<!-- END_EXTERNAL_STATS -->

---

## Competitive Programming Profiles

Six independent platform figures generated from each platform's own saved statistics, plus a separate topic and skill mastery chart. Each figure is self-contained, and solved counts are never combined across platforms.

<table>
  <tr>
    <td width="50%" valign="top">
      <p align="center"><strong>LeetCode</strong></p>
      <a href="https://leetcode.com/u/prathamkashyap/">
        <img src="docs/generated/platforms/leetcode.svg" alt="LeetCode profile figure showing problems solved, difficulty split, global rank, acceptance rate, streak and language distribution" width="100%" />
      </a>
    </td>
    <td width="50%" valign="top">
      <p align="center"><strong>Codeforces</strong></p>
      <a href="https://codeforces.com/profile/prathamkashyap">
        <img src="docs/generated/platforms/codeforces.svg" alt="Codeforces profile figure showing current and maximum rating, rank and problems solved" width="100%" />
      </a>
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <p align="center"><strong>CodeChef</strong></p>
      <a href="https://www.codechef.com/users/prathamkashyap">
        <img src="docs/generated/platforms/codechef.svg" alt="CodeChef profile figure showing overall rating, stars, league, DSA rating and rank, solved count and badges" width="100%" />
      </a>
    </td>
    <td width="50%" valign="top">
      <p align="center"><strong>HackerRank</strong></p>
      <a href="https://www.hackerrank.com/profile/prathamkashyap">
        <img src="docs/generated/platforms/hackerrank.svg" alt="HackerRank profile figure showing challenges solved, total stars and Problem Solving, C++, Java, Python and SQL skill tracks" width="100%" />
      </a>
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <p align="center"><strong>HackerEarth</strong></p>
      <a href="https://www.hackerearth.com/@prathamkashyap/">
        <img src="docs/generated/platforms/hackerearth.svg" alt="HackerEarth profile figure showing points, problems solved, submissions and earned badges" width="100%" />
      </a>
    </td>
    <td width="50%" valign="top">
      <p align="center"><strong>GeeksforGeeks</strong></p>
      <a href="https://www.geeksforgeeks.org/profile/prathamkashyap">
        <img src="docs/generated/platforms/geeksforgeeks.svg" alt="GeeksforGeeks profile figure showing coding score, difficulty distribution, streaks and practice statistics" width="100%" />
      </a>
    </td>
  </tr>
</table>

## Topic & Skill Mastery

<p align="center">
  <a href="docs/PROFILE_VISUALS.md">
    <img src="docs/generated/topic-skill-mastery.svg" alt="Circular topic and skill mastery chart with concentric Fundamental, Intermediate and Advanced LeetCode topic rings" width="72%" />
  </a>
</p>

The three rings group LeetCode topics into **Fundamental** (inner), **Intermediate** (middle) and **Advanced** (outer). Counts are topic associations and may overlap because one problem can belong to several topics. The chart is refreshed by the existing daily statistics workflow and reflects the last successful data retrieval, not a live query made when this page is opened. See the [detailed statistics report](docs/generated/external-stats.md) and the [profile visual documentation](docs/PROFILE_VISUALS.md).

---

## Repository Contents

| Path | Contents |
| :--- | :--- |
| [`codeforces/`](codeforces/) | Primary curated solution library, grouped by problem rating. |
| [`leetcode/`](leetcode/), [`codechef/`](codechef/), [`hackerrank/`](hackerrank/), [`hackerearth/`](hackerearth/), [`geeksforgeeks/`](geeksforgeeks/) | Platform folders mirroring the external profiles (for curated write-ups). |
| [`submissions/`](submissions/) | Imported submission archive (**2,623** accepted submissions across 5 platforms: [LeetCode](submissions/leetcode/) 1,071, [HackerRank](submissions/hackerrank/) 488, [CodeChef](submissions/codechef/) 414, [HackerEarth](submissions/hackerearth/) 400, [GeeksforGeeks](submissions/geeksforgeeks/) 250). |
| [`templates/`](templates/) | Copy-paste C++, Python and Java contest templates. |
| [`notes/`](notes/) | Theory, cheat sheets and [common pitfalls](notes/pitfalls/). |
| [`patterns/`](patterns/) | Algorithmic pattern notes. |
| [`interview/`](interview/) | Interview preparation material and curated cross-platform problems. |
| [`docs/`](docs/) | Documentation, generated reports and the [dashboard](docs/dashboard/index.html). |
| [`scripts/`](scripts/) | Statistics, validation and submission-import tooling. |
| `data/validation/` | Persistent multi-language validation ledger. |
| [`data/submissions/`](data/submissions/) | Metadata manifests for the submission archive (`leetcode.json`, `hackerrank.json`, `codechef.json`, `hackerearth.json`, `geeksforgeeks.json`). |

`submissions/` and `data/submissions/` hold imported raw submissions and their
manifests; they are kept separate from hand-curated solutions and are excluded
from `docs/generated/stats.md` counts.

---

## Submission Synchronization

Accepted Codeforces submissions can be synchronized in the cloud, and accepted
submissions from LeetCode, HackerRank, CodeChef, HackerEarth and GeeksforGeeks
can be imported locally from official account exports or browser-exported JSON
archives into `submissions/`:

```text
Codeforces API / Browser & Account Exports
  -> source retrieval & normalization
  -> identity, metadata and SHA-256 checks
  -> language validation (C++ / Python / Java)
  -> metadata manifest + persistent validation ledger
  -> reviewable pull request / commit into main
```

- **Implemented cloud connector:** Codeforces, using the official `user.status` API
  with `includeSources` and an authenticated API key.
- **Local export importers (`--from-file`):**
  - `scripts/import_leetcode.py` — LeetCode browser JSON export or session cookies (**1,071** submissions / **599** problems)
  - `scripts/import_hackerrank.py` — HackerRank `.json.gz` account-data export or REST export (**488** submissions / **483** problems)
  - `scripts/import_codechef.py` — CodeChef browser-exported JSON (**414** submissions / **371** problems)
  - `scripts/import_hackerearth.py` — HackerEarth browser-exported JSON (**400** submissions / **351** problems)
  - `scripts/import_geeksforgeeks.py` — GeeksforGeeks browser-exported JSON (**250** submissions / **247** problems)
- **Cloud guard:** `scripts/import_submissions` refuses real Codeforces retrieval
  outside a GitHub-hosted Actions runner, including dry runs.
- Dry runs retrieve and count in memory without writing source files, manifests,
  checkpoints, branches or pull requests.

See [Submission Import](docs/SUBMISSION_IMPORT.md) for setup, the platform
capability registry, dry runs, full-history controls and troubleshooting.

---

## Incremental Validation

Every exact source version is validated once per validation profile and then
reused until something relevant changes.

| Mechanism | Behavior |
| :--- | :--- |
| Identity | Repository-relative path, content SHA-256, platform, language, submission ID and profile fingerprint must all match. |
| Reuse | Only a successful record is reusable. Failed, skipped or environment-blocked results never become passes. |
| Revalidation | Content changes, renames, moves, metadata changes and profile changes all trigger validation. |
| Profile invalidation | Validator implementation, language rules, compiler/interpreter version, standard, flags and host toolchain are part of each language's fingerprint. |
| Validators | C++ (syntax-only compilation), Python (`compile()` only), Java (`javac -proc:none` in an isolated directory, never executed). |
| Unsupported languages | Reported explicitly with counts; for example archived JavaScript has no validator and is never marked passed. |
| Full revalidation | `python3 scripts/validate_sources.py --force` or the workflow's `force_full` input. |

The ledger lives at `data/validation/ledger.json` and contains metadata only.
See [Incremental Validation](docs/INCREMENTAL_VALIDATION.md) for the schema,
migration and persistence details.

---

## Interactive Dashboard

The [dashboard](docs/dashboard/index.html) renders the latest saved generated
data:

- Platform statistic cards with source type, retrieval status, last verified
  time.
- A searchable, filterable problem browser.
- A random-problem picker.
- Responsive layout for desktop and mobile.

It is a static snapshot viewer over generated files, not a real-time feed.

---

## Automation and Workflows

| Workflow | Trigger | Purpose |
| :--- | :--- | :--- |
| **External Statistics** | Daily at 00:00 Asia/Kolkata (midnight IST), manual dispatch | Retrieves platform profiles, regenerates badges, JSON and Markdown, updates the generated README section, and commits changes when the push is permitted. |
| **Incremental Source Validation** | Push, pull request, manual dispatch | Validates C++/Python/Java sources against the persistent ledger, reusing successful records and supporting forced full revalidation. |
| **Accepted Submission Import** | Manual-first; weekly schedule only when `CP_SUBMISSION_SYNC_ENABLED=true` | Imports accepted Codeforces submissions, validates supported sources, and opens a reviewed pull request. |

A statistics run can succeed while individual platforms fail or while published
data is outdated - each platform's own retrieval timestamp and source type are
shown rather than the workflow execution time. A failed push is a workflow
failure, not a silent success.

None of these workflows is triggered by a submission made on an external
platform. A Git push validates this repository's sources, the weekly import
archives accepted Codeforces submissions only when enabled, and the statistics
workflow refreshes saved profile data on its schedule or manual dispatch.
GitHub may delay scheduled runs during periods of high load, so midnight IST is
the scheduled start, not a guaranteed completion time.

---

## Getting Started

Repository-only checks (no external platform access):

```bash
# Regenerate local repository statistics
python3 scripts/generate_stats.py

# Run the complete unit test suite
python3 -m unittest discover tests

# Validate C++/Python/Java sources incrementally
python3 scripts/validate_sources.py --changed-files changes.bin

# Force complete revalidation
python3 scripts/validate_sources.py --force

# C++-only compatibility wrapper
python3 scripts/validate_cpp.py
```

Local validation compiles or parses local files only. Real submission retrieval
is intentionally rejected outside GitHub-hosted Actions; read
[Submission Import](docs/SUBMISSION_IMPORT.md) instead of trying to retrieve
source locally.

---

## Documentation

| Document | Purpose |
| :--- | :--- |
| [Documentation index](docs/README.md) | Entry point for all documentation. |
| [Statistics methodology](docs/STATS_METHODOLOGY.md) | How external statistics are retrieved and classified. |
| [Submission import](docs/SUBMISSION_IMPORT.md) | Platform capabilities, Codeforces connector, cloud-only operation. |
| [Incremental validation](docs/INCREMENTAL_VALIDATION.md) | Validation ledger, language profiles and migration. |
| [Profile visuals](docs/PROFILE_VISUALS.md) | Generated platform figures and the topic mastery chart. |
| [Scripts reference](scripts/README.md) | Repository automation and workflow details. |
| [Repository statistics](docs/generated/stats.md) | Generated local counts. |
| [Problem index](docs/generated/problem-index.md) | Complete solution index. |
| [External platform report](docs/generated/external-stats.md) | Full per-platform statistics with status and retrieval time. |
| [Algorithmic patterns](docs/patterns.md) / [Roadmap](docs/roadmap.md) | Study references. |

---

## Connect

- [GitHub](https://github.com/prathamkashyap)
- [LinkedIn](https://www.linkedin.com/in/prathamkashyap5)
- [Codeforces](https://codeforces.com/profile/prathamkashyap)
- [LeetCode](https://leetcode.com/u/prathamkashyap/)
- [CodeChef](https://www.codechef.com/users/prathamkashyap)

---

<sub>Maintained by Pratham Kashyap. Statistics and indexes in this repository are generated from the source tree and external profiles; they are not hand-edited.</sub>
