# Submission Import

Cloud-only synchronization of accepted competitive programming submissions into
this repository.

The importer retrieves the account owner's accepted submissions inside a
GitHub-hosted Actions runner, preserves the original submitted source text, and
opens a reviewed pull request. Source code is never downloaded into the local
developer checkout by the workflows in this repository.

> [!NOTE]
> `submissions/` and `data/submissions/` currently hold **2,623** imported
> accepted submissions across five platforms: **LeetCode** (1,071 across 599
> problems), **HackerRank** (488 across 483 problems), **CodeChef** (414 across
> 371 problems), **HackerEarth** (400 across 351 problems), and
> **GeeksforGeeks** (250 across 247 problems). Automated cloud-only Codeforces
> synchronization runs via GitHub Actions once enabled.

---

## Platform capability registry

The registry lives in `scripts/import_submissions/platforms.py`. A platform is
source-import capable only when there is a documented, permitted way to retrieve
the account owner's submitted source code. Profile statistics availability is
not treated as evidence of source-export capability.

| Platform | Source Import | Current state |
| :--- | :--- | :--- |
| Codeforces | `implemented` | Official API `user.status` with `includeSources=true`. |
| LeetCode | `local export` | Local import via `scripts/import_leetcode.py` (`--from-file` or session cookies). |
| HackerRank | `local export` | Local import via `scripts/import_hackerrank.py` (`.json.gz` account export or REST JSON). |
| CodeChef | `local export` | Local import via `scripts/import_codechef.py` (`--from-file` browser JSON export). |
| HackerEarth | `local export` | Local import via `scripts/import_hackerearth.py` (`--from-file` browser JSON export). |
| GeeksforGeeks | `local export` | Local import via `scripts/import_geeksforgeeks.py` (`--from-file` browser JSON export). |

Unregistered platforms report `not implemented`.

Every future connector must use an official documented source API or a supported
account export, respect authentication and platform restrictions, and never
bypass anti-bot protections, paywalls, or access controls. Browser cookies,
session tokens, and passwords must never be committed.

### Local LeetCode session & file export (`scripts/import_leetcode.py`)

LeetCode does not provide an official developer API key or bulk submission
download, so it remains excluded from automated GitHub Actions runs. To archive
your own accepted LeetCode submissions from your Mac into `submissions/leetcode/`
and `data/submissions/leetcode.json` without storing cookies in GitHub Actions or
git, you can import either from a browser-exported JSON file or using live
session cookies:

```bash
# Option 1: Import from a browser-exported JSON file
python3 scripts/import_leetcode.py --from-file ~/Downloads/leetcode-submissions.json --dry-run
python3 scripts/import_leetcode.py --from-file ~/Downloads/leetcode-submissions.json

# Option 2: Fetch directly using session cookies (held in memory only)
export LEETCODE_SESSION="<from browser DevTools>"
export LEETCODE_CSRF_TOKEN="<optional csrftoken from browser DevTools>"
python3 scripts/import_leetcode.py --dry-run --max-pages 1
python3 scripts/import_leetcode.py
```

Cookies are held in memory only and never written to disk. Subsequent runs are
incremental against `data/submissions/leetcode.json`.

---

## Codeforces connector

Implementation: `scripts/import_submissions/codeforces.py`.

- API: `https://codeforces.com/api/user.status` with `handle`, `from`, `count`,
  and `includeSources=true`.
- Authentication: a Codeforces API key and secret, supplied only as GitHub
  Actions secrets (`CODEFORCES_API_KEY`, `CODEFORCES_API_SECRET`). Requests are
  signed with `apiKey` and `apiSig` (SHA-512). Nothing is written to the
  repository. Keys are created at
  `https://codeforces.com/settings/api`; if the key is IP-restricted, it must
  allow the GitHub-hosted runner addresses.
- Handle: `prathamkashyap` (`https://codeforces.com/profile/prathamkashyap`).
- Identity: `user.info` is queried first and the returned handle must match the
  configured handle.
- Rate limit: at most one API request every two seconds, enforced by a
  monotonic-clock rate limiter.
- Retries: bounded retries with exponential backoff for HTTP 429/5xx and
  transient network errors. Non-retryable responses fail the run.
- Response status: every response must report `status: OK`.
- Source access: if accepted submissions are returned without any source code,
  the connector treats this as a refusal and aborts instead of falling back to
  scraping or attempting to bypass access restrictions.
- Pagination: `from` is a position offset, not a submission ID. Pages are read
  newest-first until a short page, the page limit, or a page whose submission
  IDs are all at or below the incremental checkpoint.

### Accepted verdicts

Only submissions whose verdict is exactly `OK` are archived. Wrong answers,
compilation errors, time-limit failures, runtime errors, and every other
rejected attempt are counted and discarded.

### Source validation

A submission is imported only when:

1. The verdict is exactly `OK`.
2. The source is a non-empty string.
3. A problem identifier is available.
4. The reported language maps to a known extension.

Missing source, unknown languages, and missing identifiers are counted in the
report and skipped. Nothing is fabricated. The original source text is written
unchanged, with original line endings, and the original language string is kept
in metadata.

### Language mapping

`scripts/import_submissions/languages.py` maps reported language names to
extensions (for example `GNU C++17` to `.cpp`, `PyPy 3-64` to `.py`, `Java 21`
to `.java`). Unknown languages return no extension and are reported as
unsupported.

Archived JavaScript (`.js`) files are discovered by validation but have no
JavaScript validator. They are reported explicitly as `unsupported
(javascript)`, are never recorded as passed, and their source files and
manifest entries are preserved. A cross-component test compares every extension
the importer can emit with the extensions validation discovery recognizes, so a
future mapping cannot be silently invisible.

---

## Archive layout

Imported submissions are stored separately from the manually maintained
solution directories:

```
submissions/
└── codeforces/
    └── <problem-id>/
        ├── <submission-id>.<extension>
        └── <submission-id>.<extension>
```

Example: `submissions/codeforces/1701C/123456789.cpp`.

- Every accepted submission keeps its original submission ID, so multiple
  accepted submissions for the same problem never overwrite each other.
- Components are sanitized to `[A-Za-z0-9._-]`, dots and dashes at the edges are
  stripped, and the generated path is verified to stay inside `submissions/`.
- Existing files are never overwritten. If a file already exists with the same
  SHA-256 hash it is adopted into the manifest; if the hash differs the
  submission is reported as a collision and left untouched.

---

## Metadata and manifest

Metadata is normalized into `SubmissionMetadata`
(`scripts/import_submissions/models.py`):

- Platform, account handle, submission ID, problem ID, problem title (when the
  platform provides it), language, verdict, submission timestamp, problem URL,
  original submission URL, source path, SHA-256 source hash, import method, and
  retrieval timestamp.

Fields the platform does not provide are omitted rather than invented.

The generated manifest is stored at `data/submissions/codeforces.json`:

```json
{
  "platform": "codeforces",
  "account_handle": "prathamkashyap",
  "schema_version": 1,
  "generated_at": "<ISO timestamp>",
  "sync": {
    "highest_submission_id": 123456789,
    "history_complete": true,
    "updated_at": "<ISO timestamp>"
  },
  "submissions": [
    {
      "platform": "codeforces",
      "account_handle": "prathamkashyap",
      "submission_id": "123456789",
      "problem_id": "1701C",
      "problem_title": "...",
      "language": "GNU C++17",
      "verdict": "OK",
      "submitted_at": "<ISO timestamp>",
      "problem_url": "https://codeforces.com/problemset/problem/1701/C",
      "submission_url": "https://codeforces.com/contest/1701/submission/123456789",
      "source_path": "submissions/codeforces/1701C/123456789.cpp",
      "source_sha256": "<hex digest>",
      "import_method": "codeforces.api.user_status.include_sources",
      "retrieved_at": "<ISO timestamp>"
    }
  ]
}
```

The manifest never contains source-code contents. The manifest writer refuses
entries containing source-like fields, and the reader rejects manifests that
contain them.

Unarchived accepted submissions are recorded under a separate `unresolved`
object (see below), never under `submissions`.

### Deduplication and conflicts

Submission IDs repeated within a response are counted as duplicates and
imported once. A file written before an interrupted run is adopted on the next
run when its hash matches.

When an incoming submission ID is already in the manifest, the incoming source
hash is compared with both the manifest record and the actual archived file:

- All three hashes equal: reported as an existing, confirmed duplicate.
- Any mismatch: reported as a collision. The archive is never overwritten and
  the incoming submission is not counted as imported.
- A manifest record that disagrees with its archived file is reported as an
  integrity failure.

### Unresolved submissions and periodic rescan

The checkpoint is the highest archived ID, not proof that every accepted
submission was archived. Submissions skipped for missing source, an unsupported
language, missing metadata, or a collision are stored in the manifest's
`unresolved` object with:

- The submission ID.
- A reason (`missing_source`, `unsupported_language`, `missing_problem_id`,
  `invalid_submission_id`, or `collision`).
- Attempt count and last-attempt timestamp.
- Safe hints only (problem ID and platform language string), never source.

The Codeforces `user.status` API has no general "fetch one submission by ID"
operation, so recovery uses periodic full-history rescans. When an unresolved
entry is older than the retry interval (default seven days), or when
`--rescan-unresolved` is passed, the next import scans from the earliest page.
A language that becomes mappable is therefore reconsidered. Normal runs stay
incremental; `--no-retry-unresolved` disables the automatic rescan.

An unresolved ID is never counted as archived, and a successful archive removes
it from the unresolved set. The import workflow reports unresolved counts in
its job summary.

### Incremental checkpoint

The checkpoint is the highest archived submission ID. It is stored only after
all source files for the run have been written and hash-verified, and the
manifest has been atomically prepared.

```mermaid
flowchart LR
    A[Read checkpoint] --> B{History complete?}
    B -- No --> C[Full scan, dedupe by submission ID]
    B -- Yes --> D[Scan newest first]
    D --> E{Page crosses checkpoint?}
    E -- No --> D
    E -- Yes --> F[Process page, stop]
    C --> G[Prepare files and manifest]
    F --> G
    G --> H[Update checkpoint]
```

Codeforces pages are position-based, so the checkpoint is compared against the
submission IDs inside each page rather than used as a `from` offset. Submission
IDs are never assumed to be consecutive. Reading continues until a page is
entirely at or below the checkpoint, so a page that straddles the checkpoint is
processed in full. If a previous backfill was cut short by the page limit,
`history_complete` remains false and the next run rescans history, relying on ID
deduplication rather than a fragile offset resume.

### Pagination assumptions and completeness

`history_complete` means "the end of the currently observed API result set was
reached". It does not prove that every submission that ever existed has been
archived.

The Codeforces API exposes an ordered list with an offset (`from`) and a page
size. It has no documented immutable snapshot, cursor, or per-submission
retrieval endpoint. Under the documented behavior, new submissions are added at
the front of the list:

- Prepending shifts later offsets forward, so consecutive pages overlap rather
  than leave gaps. Submission-ID deduplication handles the overlap.
- Removing or reordering entries could shift offsets backward and let an entry
  fall between two pages. Such an entry was never encountered, so it cannot be
  in the unresolved queue.

A periodic full-history rescan is therefore performed independently of the
unresolved retry queue. It re-reads the history from the earliest page and
reconsider entries that were never recorded. The cadence defaults to 30 days
and is configurable with `--full-rescan-after-days` (or the workflow input);
`0` disables it. Thirty days is a deliberate trade-off: a full scan costs about
two seconds per 100 submissions, so a typical history takes a few minutes, and
monthly recovery is cheap relative to the weekly import and the 60-minute job
limit. A periodic scan is a recovery mechanism, not a mathematical guarantee
under continuous concurrent list mutation.

`last_full_scan` advances only when a scan reaches the end of the observed
result set. Bounded or interrupted scans preserve the previous value, so a
rescan stays due until a complete pass finishes. A completed scan persists the
timestamp even when it imports nothing; otherwise the next run would repeat the
full scan. A timestamp in the future is treated as stale and due.

When the completion timestamp is the only change, the workflow prepares a
metadata-only pull request titled `Import accepted submissions: synchronization
state`. The timestamp is stored in that branch but is not on the default branch
until the pull request is merged. The existing pending-PR guard blocks duplicate
branches while it is open. The job summary distinguishes:

- Periodic rescan requested.
- Full-history traversal completed.
- Completion timestamp prepared.
- Completion timestamp persisted in the local manifest.
- Persistence on the default branch, which happens only after merge.

Manual full-history controls (`--full`, `--rescan-unresolved`, and the
workflow's `full_history` input) remain available and are distinct from an
ordinary incremental run.

For scheduled imports the cadence can be set with the optional repository
variable `CP_FULL_RESCAN_AFTER_DAYS` (default 30; `0` disables it). Manual runs
use the `full_rescan_after_days` input.

---

## Cloud-only storage behavior

- The importer runs only in GitHub Actions on `ubuntu-latest`.
- The CLI refuses to start retrieval unless `GITHUB_ACTIONS=true` and
  `RUNNER_ENVIRONMENT=github-hosted`. The guard applies to dry runs too: a dry
  run avoids persistent writes, not source retrieval. The import workflow also
  verifies both variables.
- These environment checks prevent accidental local execution but are a policy
  guard, not a cryptographic proof of runner identity, because environment
  variables can be set by whoever controls the process.
- Source text is held in memory during the run and written only to the runner's
  temporary workspace, so it can be committed to a branch and pull request.
- Source is never printed, never placed in manifests or reports, never uploaded
  as an artifact, and never cached.
- Workflow artifacts containing source code are not used.
- Exceptions and logs carry submission IDs and counts, not source text.
- After the job, no source file remains on the developer machine. The only
  persistent archive is the GitHub repository.
- Local tests use synthetic fixtures and mocked network responses exclusively.

---

## GitHub Actions workflow

Workflow: `.github/workflows/import-accepted-submissions.yml`.

### Permissions

```yaml
permissions:
  contents: write
  pull-requests: write
```

`GITHUB_TOKEN` is used for pushing the import branch and opening the pull
request. No personal access token is required.

### Manual inputs

| Input | Type | Default | Meaning |
| :--- | :--- | :--- | :--- |
| `dry_run` | boolean | `true` | Retrieve and validate only; write nothing. |
| `max_pages` | number | `1` | Maximum submission pages to read; `0` means no limit. |
| `full_history` | boolean | `false` | Ignore the incremental checkpoint and scan the full history. |
| `full_rescan_after_days` | number | `30` | Periodic full-history recovery interval; `0` disables it. |

### Running a dry run

1. Configure the repository secrets `CODEFORCES_API_KEY` and
   `CODEFORCES_API_SECRET`.
2. Open **Actions -> Import Accepted Submissions -> Run workflow**.
3. Keep `dry_run` enabled and choose `max_pages` (`1` for a quick check, `0` for
   the full history).
4. Inspect the job summary: accepted submissions, importable files, existing and
   duplicate IDs, missing source, unsupported languages, collisions, retrieval
   failures, and checkpoint state.

A dry run contacts the Codeforces API from the runner, validates metadata and
source responses, and writes no source file, no manifest, no commit, and no pull
request.

### Initial historical import

1. Run a dry run with `max_pages: 0` and review the counts.
2. Run again with `dry_run: false` and `max_pages: 0` (or a smaller page limit to
   import in stages).
3. Before opening a pull request, the workflow validates the imported sources
   with every available language validator (C++, Python, Java) against
   `data/validation/ledger.json`, records successful validations, reports
   unsupported languages explicitly, and verifies every archived source hash
   against the submission manifest. A supported submission that fails
   validation blocks the pull request.
4. The workflow creates a unique branch
   (`import/codeforces-<run-id>-<attempt>`), commits `submissions/`,
   `data/submissions/`, and `data/validation/` together, pushes it, and opens a
   pull request against `main`.
5. Review the archived source files, ledger records, and manifest, then merge
   manually. The workflow never merges automatically and never force-pushes.

No pull request is opened when there are no changes.

### Incremental synchronization

After a merged import records `history_complete: true`, later runs read newest
submissions first and stop after the page that crosses the stored checkpoint.
Only new accepted submissions are written. Scheduled runs always operate in this
incremental mode once history is complete.

### Enabling scheduled imports

The weekly schedule (Monday 03:00 UTC) is inert unless the repository variable:

```
CP_SUBMISSION_SYNC_ENABLED=true
```

is set under **Settings -> Secrets and variables -> Actions -> Variables**. The
workflow job condition checks this variable. Leaving it unset keeps scheduled
imports disabled.

### Preventing overlapping import pull requests

Before a non-dry-run import, the workflow searches open pull requests with
`Import accepted submissions in:title`. If one exists, the run reports it and
exits successfully without contacting the API or creating another branch. A
`concurrency` group also serializes workflow runs.

---

## Troubleshooting

### Authentication failures

- `CODEFORCES_API_KEY` / `CODEFORCES_API_SECRET` missing: the workflow fails
  with an explicit message. Add both repository secrets.
- Invalid key or secret: Codeforces returns a failed API response; the run fails
  with the API comment. Regenerate the key in Codeforces settings.
- Wrong handle: `user.info` verification fails before any source retrieval.

### Source access refused

`includeSources` is only available when requesting submissions for your own
account with an authenticated request. The importer aborts with a source-access
error rather than scraping submission pages or attempting to bypass access
restrictions. Confirm the key belongs to the configured handle.

### Rate limits

The connector already enforces two seconds between requests and retries HTTP
429 with backoff. If runs still hit limits, lower `max_pages` and import in
stages, or wait before rerunning.

### Publication failures

- The import workflow needs `contents: write` and `pull-requests: write`.
- Branch protection rules on `main` may block `github-actions[bot]`; the import
  workflow only pushes a new branch, which normally avoids this.
- The `Update External Stats` workflow pushes directly to `main`; if it fails
  with HTTP 403, enable **Settings -> Actions -> General -> Workflow
  permissions -> Read and write permissions**, or allow the Actions bot to push
  to the protected branch. Repository settings are not changed by code.

### Manifest conflicts

A manifest belongs to one platform and one handle. Importing with a different
handle fails instead of mixing archives.

---

## Metrics are kept separate

- Platform profile totals (solved counts shown on Codeforces and other
  profiles) describe activity on external accounts.
- Repository submission-file totals describe files archived in this repository.

They are different metrics and are never combined into a single solved total.
The existing repository statistics also ignore `submissions/` and `data/`, so
imported sources do not alter the manually maintained solution counts.

---

## Testing

`tests/test_submission_import.py` covers response parsing, verdict filtering,
missing source, language mapping, path sanitization, deduplication, multiple
accepted submissions per problem, checkpoint handling, pagination, API errors
and rate limits, unauthorized source responses, dry-run behavior, collision
protection, manifest generation, and capability reporting. All network access is
mocked; fixtures are synthetic.

```bash
python3 -m unittest discover tests
```
