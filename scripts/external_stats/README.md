# External Statistics Documentation

## Overview

The external statistics system retrieves public profile information from competitive programming platforms and keeps it separate from the repository's actual solution files.

## Browser Rendering Support

For client-rendered profile pages (LeetCode, CodeChef, HackerEarth, GeeksforGeeks), the system can use browser rendering to extract data that is not available in the initial HTML.

### Installing Browser Support

To enable browser rendering:

1. Install dependencies:
   ```bash
   pip3 install -r requirements.txt
   ```

2. Install Playwright browser:
   ```bash
   playwright install chromium
   ```

### Fallback Behavior

If Playwright is not installed, the system will:
- Attempt simple HTTP scraping as a fallback
- Mark platforms as unavailable if data cannot be extracted from static HTML
- Continue to work for platforms with official APIs (Codeforces) or static profiles (HackerRank)

Browser rendering is optional. The system will function without it, but may not retrieve data from client-rendered pages.

## How Profile Discovery Works

The system automatically discovers profile URLs from repository README files:

1. Scans README.md and platform-specific README files (leetcode/, codechef/, codeforces/, etc.)
2. Extracts URLs using platform-specific patterns
3. Extracts usernames from URLs
4. No manual username configuration required

If you update a profile URL in a README, the system will automatically discover the new username on the next refresh.

## Supported Platforms

| Platform | Primary method | Notes |
|----------|----------------|-------|
| Codeforces | Official API | Rating, rank, solved count (rate limited) |
| LeetCode | Public GraphQL | Profile metrics and optional topic counts |
| CodeChef | Embedded profile state | Rating, ranks, solved count, badges |
| HackerRank | Public REST endpoints | Skill badges, stars, challenge counts |
| HackerEarth | Public JSON API | Points, solved count, submissions, badges |
| GeeksforGeeks | Embedded state and practice API | Score, difficulty breakdown, streaks, POTD |

Current per-platform status, source type and retrieval time are always reported
in `docs/generated/external-stats.md`, never assumed from this table.

## Status Meanings

- **success**: Statistics successfully retrieved from the platform
- **partial**: Some statistics retrieved, but not all
- **unavailable**: Platform could not retrieve statistics (no data in page or no profile)
- **unconfigured**: No provider available for this platform
- **failed**: Error occurred during retrieval (network, etc.)

## How to Refresh Statistics

Run the external statistics generator:

```bash
python scripts/external_stats.py
```

This will:
1. Discover profiles from repository READMEs
2. Fetch statistics from platforms with available APIs or scrape public profiles
3. Generate `docs/generated/external-stats.json`
4. Generate `docs/generated/external-stats.md`

## Important Distinction

**External account statistics** (`docs/generated/external-stats.md`) describe
progress on external platform accounts.

**Repository file statistics** (`docs/generated/stats.md`) describe files in
this GitHub repository.

These are separate concepts and are never combined. See the generated reports
for current values rather than hardcoded numbers.

## Architecture

```
scripts/
├── external_stats.py          # Main entry point
└── external_stats/
    ├── __init__.py            # Package initialization
    ├── models.py              # Data models (PlatformStats, RetrievalStatus)
    ├── discovery.py           # Profile URL discovery from READMEs
    ├── external_stats.py      # Orchestration and generation
    ├── codeforces.py          # Codeforces provider (official API)
    ├── leetcode.py            # LeetCode provider (public profile scrape)
    ├── codechef.py            # CodeChef provider (public profile scrape)
    ├── hackerearth.py         # HackerEarth provider (public profile scrape)
    ├── hackerrank.py          # HackerRank provider (public profile scrape)
    └── geeksforgeeks.py       # GeeksforGeeks provider (public profile scrape)
```

## Adding a New Platform

To add support for a new platform:

1. Add URL patterns to `discovery.py` in `PLATFORM_PATTERNS`
2. Create a new provider file (e.g., `newplatform.py`)
3. Implement `fetch_newplatform_stats(username, profile_url)` function
4. Add the provider to `PROVIDERS` dict in `external_stats.py`
5. Run the script to test

The provider should return a `PlatformStats` object with appropriate status and metrics.

## Retrieval Methods

1. **Official API** - Preferred when available (e.g., Codeforces)
2. **Public Profile Scrape** - When no API exists, attempt to extract visible data from the public profile page
3. **Browser Rendering** - For client-rendered pages using Playwright (requires `pip3 install -r requirements.txt` and `playwright install chromium`)
4. **Network Inspection** - Capture and inspect public network requests (XHR, fetch, JSON, GraphQL) during page rendering to extract structured data

## Security

- Only public APIs and public profile information are accessed
- No passwords, session cookies, or authentication tokens are used
- No CAPTCHA bypass or anti-bot circumvention
- Read-only access only
- No account modification or problem submission

## Current Retrieved Statistics

Current values are generated, not maintained here. See
[`docs/generated/external-stats.md`](../../docs/generated/external-stats.md) for
per-platform metrics, status, source type and retrieval timestamps.

## Browser Rendering Limitations

Browser rendering with Playwright is optional. It helps with client-rendered
profiles but does not guarantee extraction: some platforms expose statistics
only through complex client state or authenticated endpoints. Providers are
isolated, so a failure on one platform does not stop the others. Check the
generated report for actual per-platform status rather than assuming a method
always succeeds.
