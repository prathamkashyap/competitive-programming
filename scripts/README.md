# Repository Automation Scripts

This directory contains scripts for generating statistics, validating code, and fetching external platform data.

---

## Available Scripts

### generate_stats.py

Scans the repository and generates local statistics from the filesystem.

**What it does:**
- Counts code files by language, platform, and category
- Generates problem index with metadata
- Creates `docs/generated/stats.md`, `docs/generated/problem-index.md`, and `docs/generated/problem-index.json`

**Usage:**
```bash
python3 scripts/generate_stats.py
```

**Output:**
- `docs/generated/stats.md` - Repository statistics in markdown
- `docs/generated/problem-index.md` - Problem index in markdown
- `docs/generated/problem-index.json` - Problem index in JSON

---

### external_stats.py

Retrieves statistics from external competitive programming platforms.

**What it does:**
- Discovers profile URLs from README files
- Fetches statistics from Codeforces, LeetCode, CodeChef, HackerRank, HackerEarth, GeeksforGeeks
- Uses official APIs, public GraphQL, and structured profiles
- Falls back to clearly labelled snapshots when live retrieval fails
- Preserves each platform's own retrieval timestamp, source type and status
- Generates badges and updates only the marked README statistics section

**Usage:**
```bash
python3 scripts/external_stats.py
```

**Output:**
- `docs/generated/external-stats.json` - Platform statistics in JSON
- `docs/generated/external-stats.md` - Platform statistics in markdown
- `docs/generated/badges/` - One SVG badge per platform plus the repository badge
- Updated `README.md` external-statistics section (no badge images)

**Behavior:**
- Per-platform failures are isolated and reported.
- If no platform yields usable data, it exits non-zero and leaves previous
  output unchanged.
- Generated output is validated before badges and README are updated.

**Platform methods:**
- Codeforces: Official API (rate limited to 1 req/2s)
- LeetCode: Public GraphQL API with browser fallback
- CodeChef: Embedded Drupal.settings JSON
- HackerRank: Public REST API
- HackerEarth: Public API with browser supplement
- GeeksforGeeks: Embedded state with API supplement

See [docs/STATS_METHODOLOGY.md](../docs/STATS_METHODOLOGY.md) for detailed methodology.

---

### validate_sources.py

Incrementally validates source files against a persistent, version-controlled,
multi-language ledger.

**What it does:**
- Finds known source files in the repository or explicit scan paths
- Skips a file only when its path identity, content hash, metadata and that
  language's validation profile match a previously successful record
- Validates new, modified, renamed, moved, or profile-invalidated files
- Removes records for deleted files and checks submission manifests for stale
  references
- Records only successful validations in `data/validation/ledger.json`
- Reports unsupported languages and environment-blocked files explicitly; they
  are never recorded as validated
- Reports paths, statuses and counts only; diagnostics that could quote source
  are not echoed

**Language validators:**
- C++ (`g++`, `clang++`, or `c++`): syntax-only compilation with a bounded
  object-compilation fallback
- Python (running interpreter): `compile()` in memory, no execution, no bytecode
- Java (`javac`): isolated temporary compilation with `-proc:none`, no execution

**Usage:**
```bash
# Incremental full scan
python3 scripts/validate_sources.py

# Incremental validation from a git name-status diff
python3 scripts/validate_sources.py --changed-files changes.bin

# Validate only the imported submission archive
python3 scripts/validate_sources.py --path submissions

# Validate only selected languages
python3 scripts/validate_sources.py --language cpp --language python

# Explicit full revalidation of every supported language
python3 scripts/validate_sources.py --force
```

`validate_cpp.py` remains as a C++-only compatibility wrapper equivalent to
`validate_sources.py --language cpp`.

See [docs/INCREMENTAL_VALIDATION.md](../docs/INCREMENTAL_VALIDATION.md) for the
ledger schema, migration, and change-detection rules.

**Toolchain requirements:**
- C++: g++, clang++, or c++ with C++20 support
- Python: the running `python3`
- Java: `javac`
- On macOS: `xcode-select --install`
- On Ubuntu/Debian: `sudo apt install g++`

---

## GitHub Actions

The repository uses three GitHub Actions workflows:

### .github/workflows/cpp-validation.yml

Display name: `Incremental Source Validation`. Runs on push, pull request, and
manual dispatch to validate source compilation incrementally across every
supported language.

**Triggers:**
- Push to main
- Pull requests
- Manual dispatch with an optional `force_full` input
- Changes to C++/Python/Java files, submissions, validation data, templates,
  scripts, tests, or the workflow

**Steps:**
1. Verify C++ compiler
2. Run unit tests
3. Run statistics generator
4. Determine changed files from the event
5. Run incremental multi-language validation against `data/validation/ledger.json`
6. Persist the ledger back to the branch with rebase/retry and ledger merge
   (skipped for fork pull requests)

### .github/workflows/update-external-stats.yml

Runs daily at 00:00 Asia/Kolkata (midnight IST) and on manual trigger to update external platform statistics.

**Triggers:**
- Schedule: `0 0 * * *` with `timezone: Asia/Kolkata` (midnight IST)
- Manual: `workflow_dispatch` (trigger from GitHub Actions UI)

**Steps:**
1. Run statistics generator
2. Run external statistics generator
3. Commit generated files (badges, external-stats JSON/MD, README)
4. Push changes

**Commit message:** `Update external platform statistics`

The workflow declares `contents: write` so `GITHUB_TOKEN` can publish the commit.
If repository workflow permissions are restricted, enable read/write access in
Settings -> Actions -> General.

### .github/workflows/import-accepted-submissions.yml

Imports accepted submission source code from supported platforms inside a
GitHub-hosted runner and opens a reviewed pull request. It never stores
submission source on the local developer machine.

**Triggers:**
- Manual: `workflow_dispatch` with `dry_run` (default true) and `max_pages` (default 1)
- Schedule: weekly, only when the repository variable `CP_SUBMISSION_SYNC_ENABLED=true`

A non-dry-run import validates the submission archive with every available
language validator (`--validate-sources`) before writing the manifest and
opening the pull request. Unsupported languages are reported, never marked as
validated, and a supported submission that fails validation blocks the PR.

The CLI rejects source retrieval unless `GITHUB_ACTIONS=true` and
`RUNNER_ENVIRONMENT=github-hosted`; this includes dry runs. Accepted submissions
that could not be archived are tracked in the manifest's `unresolved` set and
retried by full-history rescans. A separate periodic full-history rescan
(default 30 days, configurable) recovers entries that were never encountered
because offset pagination cannot prove completeness if the result set shrinks.

See [docs/SUBMISSION_IMPORT.md](../docs/SUBMISSION_IMPORT.md) for setup,
platform capabilities, and the Codeforces connector.

---

## Quick Reference

| Script | Purpose | Runtime |
| :--- | :--- | :--- |
| `generate_stats.py` | Local repository statistics | ~1s |
| `external_stats.py` | Fetch external platform stats | ~10-30s |
| `validate_sources.py` | Incremental multi-language validation | varies |
| `validate_cpp.py` | C++-only validation wrapper | ~30-60s |

---

## Tips

- Run `generate_stats.py` after adding new solutions to update counts
- Run `external_stats.py` manually if you need fresh stats before the daily run
- Run `validate_cpp.py` locally before pushing to catch compilation errors early

---

[← Back to Main Repository](../README.md)
