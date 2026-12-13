# Incremental Code Validation

Source validation is content-aware, language-aware, and incremental. Each exact
source version is validated once per language validation profile and then
skipped until its identity, contents, or validation conditions change.

The durable record lives in a version-controlled ledger at:

```
data/validation/ledger.json
```

It is not stored in a GitHub Actions cache or an artifact. A cache eviction
cannot lose validation history.

---

## Supported validators

`scripts/validation/validators.py` is the language validator registry.

| Language | Validator behavior | Availability |
| :--- | :--- | :--- |
| C++ | Syntax-only compilation, with a bounded object-compilation fallback. | Requires `g++`, `clang++`, or `c++`. |
| Python | `compile()` in memory. Never executed, no bytecode or `__pycache__` written. | Uses the running Python interpreter. |
| Java | `javac -proc:none` in an isolated temporary directory, preserving package structure and the public type filename. Never executed. | Requires `javac`. |

Other languages that can appear in the submission archive (for example Kotlin,
Ruby, or Rust) have no validator. They are reported as `unsupported` with their
language name and are never recorded as passed. When a validator is added to the
registry and its toolchain is available, previously unsupported files become
eligible on the next run.

Unavailable toolchains are reported as unsupported with an explicit reason.
A skipped or environment-blocked file is never a successful record.

---

## What identifies an already validated file

A record is reusable only when **all** of the following match:

- Normalized repository-relative path.
- SHA-256 of the exact source bytes.
- Platform derived from the path (`codeforces`, `submissions/codeforces`, ...).
- Language.
- Submission identity where applicable (the submission ID for
  `submissions/<platform>/<problem>/<submission-id>.<ext>`).
- That language's validation profile fingerprint.
- Validation result is exactly `passed`.

Failed, interrupted, unsupported, skipped, or environment-blocked results are
never stored as reusable passes. A file with a different path is a different
target even when its content hash is identical.

---

## Ledger schema (version 2)

```json
{
  "schema_version": 2,
  "records": {
    "submissions/codeforces/1701A/123456789.cpp": {
      "path": "submissions/codeforces/1701A/123456789.cpp",
      "sha256": "<64 hex characters>",
      "platform": "codeforces",
      "language": "cpp",
      "submission_id": "123456789",
      "validation_profile": "<64 hex characters>",
      "toolchain": {
        "compiler": "g++",
        "version": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0",
        "standard": "c++20",
        "flags": ["-std=c++20", "-Wall", "-Wextra"]
      },
      "result": "passed",
      "validator_version": "2.1.0",
      "validated_at": "<ISO-8601 UTC timestamp>"
    }
  }
}
```

The document is deterministic: sorted record keys, sorted JSON keys, two-space
indentation, trailing newline. Records contain metadata only. The loader and
writer both reject source-like fields, and source code is never printed.

### Migration from the C++-only ledger

The previous schema (version 1) lived at
`data/validation/cpp-ledger.json`. On load:

- Successful records with a valid path, SHA-256, and profile are preserved and
  normalized with `language: cpp`.
- Failed, incomplete, or malformed records are dropped and counted.
- The migrated document is written as schema version 2 to
  `data/validation/ledger.json` on the next successful save (a run with no
  validation failures), and the legacy file is removed only after that save.

Migrated records keep their original profile fingerprint. They are reused only
if that fingerprint still matches the current C++ profile; otherwise they are
preserved but inert until revalidated.

A version 2 record that lacks a language field is normalized from its file
extension when loaded. This is a compatibility measure, not a validated
identity: the record is still reusable only when its content hash, profile, and
path-derived metadata all match.

Submissions that could not be archived are tracked separately in the submission
manifest (`data/submissions/`), not in this ledger. See
[SUBMISSION_IMPORT.md](SUBMISSION_IMPORT.md).

---

## What triggers revalidation

| Event | Behavior |
| :--- | :--- |
| New source file | Validate |
| Unchanged validated file | Skip |
| Source contents modified | Revalidate |
| File renamed | Old record removed; new path validated even when content is unchanged |
| File moved to another directory | Same as rename |
| File deleted | Record removed; file is not compiled; submission manifests are checked for stale references |
| New submission ID | New path and identity; validate even when source text matches another submission |
| Identical already-imported submission | Importer deduplicates by submission ID; no new file or record |
| Same submission ID with conflicting contents | Importer preserves the existing file and reports a collision; the conflicting source is not validated |
| Platform or language metadata changed | Record no longer matches; revalidate |
| A language validator or toolchain changed | The affected language population is revalidated |
| Explicit force request | Every eligible file in every supported language is revalidated |

A deletion is a repository-integrity event, never a successful validation.

---

## Per-language validation profiles

Each language has its own profile (`scripts/validation/profile.py` and
`validators.py`). A profile includes:

- Language validator version and a SHA-256 over the implementation files that
  affect that language.
- That language's rules (extensions, standard, flags, mode).
- Toolchain identity and normalized version (`g++`, the Python interpreter, or
  `javac`).
- Host OS and machine architecture.

The fingerprint is the SHA-256 of the canonical JSON profile. Shared core files
plus only that language's validator files are hashed, so editing
`python_lang.py` cannot invalidate C++ records and editing `cpp.py` cannot
invalidate Python records. A change to the shared runner or ledger logic affects
all languages because it changes behavior for all of them. Registry rule changes
are captured through each language's embedded rules rather than the registry
module's file hash, so adding another language does not invalidate existing
ones.

When a changed-files run finds ledger records but none matching a language's
current profile, it escalates **that language** to a full scan. A Python
validator change therefore revalidates Python files without recompiling C++.
Unrelated documentation and README changes are not part of any profile.

Full revalidation across every supported language is available with `--force`
or the workflow's `force_full` input.

---

## Persistence and concurrency

The ledger is committed to the repository:

- **Push to `main` or manual runs:** the updated ledger is committed and pushed
  to the checked-out branch with `GITHUB_TOKEN`.
- **Pull requests from this repository:** the updated ledger is committed back
  to the pull request head branch, so later commits in the same PR reuse the
  records instead of revalidating the same files.
- **Pull requests from forks:** the token is read-only, so ledger updates cannot
  be pushed to the fork. Validation still runs, but later runs may revalidate
  unchanged files.

Concurrency is handled in layers:

- Each workflow has its own concurrency group, which serializes runs of that
  workflow on the same ref.
- Separate workflow concurrency groups do **not** serialize repository writes
  across different workflows. The statistics and validation workflows can
  therefore race when both push to `main`.
- Both push steps use a bounded fetch/rebase/retry loop and fail loudly when the
  update cannot be persisted. Nothing is silently discarded.
- The retry starts from a clean tree. The validation workflow restores the
  known generated statistics after its integrity check; the statistics workflow
  stages every generated output it produces. A dirty tree aborts the retry
  instead of attempting a rebase.
- A ledger conflict during rebase is resolved by
  `scripts/validation/merge_ledger.py` with a three-way merge using the rebase
  base stage: a deletion on either side wins over a modification, independent
  additions are preserved, and for the same path the greatest
  `(validated_at, sha256, profile)` tuple wins. This cannot resurrect a deleted
  record the way a plain union can.
- After every successful rebase (and before the first push), the ledger is
  reconciled against the checkout: a record survives only when its path is a
  regular file inside the repository, its SHA-256 matches the file, and its
  path-derived platform, language, and submission identity match. Records
  outside an explicit reconciliation scope are preserved.
- Pushes made with `GITHUB_TOKEN` do not trigger new workflow runs, so a
  ledger-only commit cannot create an infinite validation loop. A human-pushed
  ledger-only commit runs once, skips every file, and produces no new commit.

No GitHub Actions cache or artifact is required for correctness.

---

## How GitHub Actions events are handled

- **Push:** compares `github.event.before` with `github.event.after`. A new or
  force-pushed branch without a usable base commit falls back to a full scan.
- **Pull request:** computes the merge base of the fetched base branch and the
  checked-out head, then diffs base to head. This covers every commit currently
  in the PR, not just the latest push; the PR-branch ledger commit makes those
  results available to later runs.
- **Manual dispatch:** `force_full` revalidates everything; otherwise a full
  scan runs incrementally against the ledger.
- **No ledger yet:** a changed-files run performs a full baseline scan on the
  first execution.

---

## Scope

A normal repository scan covers the existing solution, template, and other
source directories for every known source extension. It ignores `submissions/`
and `data/`, so imported submissions stay separate from the manually maintained
solutions.

The import workflow explicitly validates the `submissions/` archive after an
import and before its pull request is opened.

---

## Importer integration

A non-dry-run import can pass `--validate-sources`. After retrieving and writing
submissions, and before writing the manifest or checkpoint, the importer:

1. Builds every available language validator context.
2. Validates the submission archive against `data/validation/ledger.json`,
   reusing matching records and validating new or changed files.
3. Reports unsupported languages explicitly.
4. Raises an error if any supported submission fails validation, so no manifest,
   checkpoint, commit, branch, or pull request is produced.

A dry run never builds validators, writes sources, or touches the ledger.

---

## Reporting

The validator reports:

- Per-language and total validated, revalidated, skipped, failed, unsupported,
  and deleted counts.
- Unsupported languages and their counts.
- Ledger record count, migration counts, and whether the ledger changed or was
  saved.
- Which languages were escalated after a profile change.
- Stale submission manifest references.

Only paths, statuses, and counters are reported. Compiler diagnostics can quote
source lines, so raw compiler stderr is not printed. Exit status is non-zero when
any file fails or a submission manifest references a missing archived file.

---

## Baseline evidence

The successful Ubuntu CI run `48939069915` validated all 507 C++ files at commit
`fda817b4573b2f9b338f8daac64ed7273a2f6c12` with g++ 15.2.0, C++20, and
`-Wall -Wextra`. Before this redesign, the workflow file at that commit was
byte-identical to the checkout's workflow file.

That evidence establishes C++ source validity at the baseline, but it was
produced by the previous validator implementation. Because profiles include the
new implementation, the ledger is not pre-seeded from that run. The first
execution of the new validator on a GitHub-hosted Ubuntu runner establishes the
ledger baseline. A local macOS Clang PBDS header failure is an environment
limitation, not evidence that the source is invalid.

---

## Limitations

- Validators exist for C++, Python, and Java only. Other archived languages are
  reported as unsupported.
- Java validation compiles each file alone; sources that depend on other files
  from the same submission may fail.
- Fork pull requests cannot persist ledger updates.
- Direct pushes of ledger commits to protected branches can require repository
  settings that allow the Actions token to push.
- Compiler diagnostics are not echoed, so failures must be reproduced locally
  for detailed messages.
