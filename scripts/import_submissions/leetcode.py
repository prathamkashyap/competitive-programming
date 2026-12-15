"""
LeetCode submission source connector (local session-authenticated export).

Uses LeetCode's session-authenticated GraphQL and REST endpoints
(``/graphql`` for identity verification and ``/api/submissions/`` for paginated
submission history with source code). Session cookies are supplied in memory at
runtime and are never persisted to the repository, manifests, or logs.
"""

import hashlib
import json
import time
import urllib.error
import urllib.parse
import urllib.request
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Callable, Dict, Iterator, List, Optional, Set, Tuple

from .codeforces import RateLimiter
from .languages import extension_for_language
from .manifest import (
    ManifestError,
    empty_manifest,
    existing_submission_ids,
    highest_submission_id,
    is_history_complete,
    load_manifest,
    manifest_path,
    merge_submissions,
    save_manifest,
    unresolved_submissions,
    update_sync_state,
    update_unresolved,
)
from .models import SubmissionMetadata
from .paths import build_submission_path, relative_path
from .reporting import ImportReport

LEETCODE_BASE_URL = "https://leetcode.com"
LEETCODE_GRAPHQL_URL = "https://leetcode.com/graphql"
LEETCODE_SUBMISSIONS_URL = "https://leetcode.com/api/submissions/"
LEETCODE_RATE_LIMIT_SECONDS = 1.5
LEETCODE_DEFAULT_PAGE_SIZE = 20
LEETCODE_IMPORT_METHOD = "leetcode.api.submissions"

_RETRYABLE_HTTP_CODES = {429, 500, 502, 503, 504}
_AUTH_HTTP_CODES = {401, 403}
_USER_AGENT = (
    "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) "
    "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36"
)


class LeetCodeError(Exception):
    """Base class for LeetCode connector errors."""


class LeetCodeAPIError(LeetCodeError):
    """Raised for a failed or malformed LeetCode API response."""


class LeetCodeAuthError(LeetCodeError):
    """Raised when the configured session cookies or handle are invalid."""


class LeetCodeCloudflareError(LeetCodeAPIError):
    """Raised when Cloudflare blocks the REST submissions endpoint."""


def _short(value: object, limit: int = 200) -> str:
    text = " ".join(str(value or "").split())
    return text[:limit]


def _int_id(value: Any) -> Optional[int]:
    try:
        return int(str(value))
    except (TypeError, ValueError):
        return None


def _iso_timestamp(seconds: Any) -> Optional[str]:
    if not isinstance(seconds, (int, float)):
        return None
    try:
        return datetime.fromtimestamp(int(seconds), tz=timezone.utc).isoformat()
    except (OverflowError, OSError, ValueError):
        return None


def _iso_now(now: Optional[datetime] = None) -> str:
    moment = now or datetime.now(timezone.utc)
    if moment.tzinfo is None:
        moment = moment.replace(tzinfo=timezone.utc)
    return moment.astimezone(timezone.utc).isoformat()


class LeetCodeClient:
    """Minimal session-authenticated LeetCode client with rate limiting and retries."""

    def __init__(
        self,
        handle: str,
        session_cookie: str,
        csrf_token: Optional[str] = None,
        opener: Optional[Callable[..., Any]] = None,
        sleep: Callable[[float], None] = time.sleep,
        clock: Callable[[], float] = time.monotonic,
        rate_limit_seconds: float = LEETCODE_RATE_LIMIT_SECONDS,
        max_retries: int = 3,
        initial_backoff: float = 2.0,
        backoff_factor: float = 2.0,
        timeout: float = 30.0,
    ) -> None:
        self.handle = (handle or "").strip()
        if not self.handle:
            raise ValueError("A LeetCode username/handle is required")
        self._session_cookie = (session_cookie or "").strip()
        if not self._session_cookie:
            raise ValueError("A LEETCODE_SESSION cookie is required")
        self._csrf_token = (csrf_token or "").strip()
        self._opener = opener or urllib.request.urlopen
        self._sleep = sleep
        self._timeout = timeout
        self._max_retries = max(0, int(max_retries))
        self._initial_backoff = max(0.0, float(initial_backoff))
        self._backoff_factor = max(1.0, float(backoff_factor))
        self._rate_limiter = RateLimiter(rate_limit_seconds, sleep=sleep, clock=clock)
        self._use_graphql = False

    def _redact(self, text: str) -> str:
        for secret in (self._session_cookie, self._csrf_token):
            if secret:
                text = text.replace(secret, "[redacted]")
        return text

    def _headers(self, is_graphql: bool = False) -> Dict[str, str]:
        cookie_parts = ["LEETCODE_SESSION=%s" % self._session_cookie]
        if self._csrf_token:
            cookie_parts.append("csrftoken=%s" % self._csrf_token)
        headers = {
            "Cookie": "; ".join(cookie_parts),
            "Referer": LEETCODE_BASE_URL + "/",
            "Origin": LEETCODE_BASE_URL,
            "User-Agent": _USER_AGENT,
            "Accept": "application/json, text/plain, */*",
        }
        if self._csrf_token:
            headers["x-csrftoken"] = self._csrf_token
        if is_graphql:
            headers["Content-Type"] = "application/json"
        return headers

    def _request_json(
        self,
        url: str,
        data: Optional[bytes] = None,
        is_graphql: bool = False,
    ) -> Dict[str, Any]:
        delay = self._initial_backoff
        for attempt in range(self._max_retries + 1):
            self._rate_limiter.wait()
            req = urllib.request.Request(
                url,
                data=data,
                headers=self._headers(is_graphql=is_graphql),
                method="POST" if data is not None else "GET",
            )
            try:
                with self._opener(req, timeout=self._timeout) as response:
                    raw = response.read()
                try:
                    payload = json.loads(raw.decode("utf-8"))
                except (UnicodeDecodeError, ValueError):
                    raise LeetCodeAPIError("Invalid JSON from LeetCode") from None
                if not isinstance(payload, dict):
                    raise LeetCodeAPIError("Unexpected LeetCode response format")
                return payload
            except urllib.error.HTTPError as error:
                if error.code in _AUTH_HTTP_CODES:
                    body_preview = ""
                    try:
                        body_preview = error.read(1024).decode("utf-8", errors="replace").lower()
                    except Exception:
                        body_preview = ""
                    cf_header = ""
                    try:
                        cf_header = str((error.headers or {}).get("cf-mitigated") or "").lower()
                    except Exception:
                        cf_header = ""
                    if (
                        "just a moment" in body_preview
                        or "cloudflare" in body_preview
                        or "error code: 1010" in body_preview
                        or "challenge" in cf_header
                    ):
                        raise LeetCodeCloudflareError(
                            "Cloudflare challenged %s (HTTP %s)"
                            % (self._redact(_short(url)), error.code)
                        ) from None
                    raise LeetCodeAuthError(
                        "LeetCode rejected session authentication (HTTP %s); "
                        "refresh LEETCODE_SESSION and csrftoken" % error.code
                    ) from None
                if error.code in _RETRYABLE_HTTP_CODES and attempt < self._max_retries:
                    self._sleep(delay)
                    delay *= self._backoff_factor
                    continue
                raise LeetCodeAPIError(
                    "LeetCode HTTP %s for %s"
                    % (error.code, self._redact(_short(url)))
                ) from None
            except (urllib.error.URLError, TimeoutError, ConnectionError):
                if attempt < self._max_retries:
                    self._sleep(delay)
                    delay *= self._backoff_factor
                    continue
                raise LeetCodeAPIError("LeetCode network failure") from None

        raise LeetCodeAPIError("LeetCode request failed")

    def verify_handle(self) -> str:
        """Verify the session belongs to the configured LeetCode handle."""
        body = json.dumps(
            {"query": "query { userStatus { username isSignedIn } }"}
        ).encode("utf-8")
        payload = self._request_json(LEETCODE_GRAPHQL_URL, data=body, is_graphql=True)
        if payload.get("errors"):
            raise LeetCodeAPIError(
                "LeetCode GraphQL error: %s"
                % self._redact(_short(payload.get("errors")))
            )
        user_status = (payload.get("data") or {}).get("userStatus") or {}
        if not user_status.get("isSignedIn"):
            raise LeetCodeAuthError(
                "LeetCode session is not signed in; refresh LEETCODE_SESSION"
            )
        username = str(user_status.get("username") or "").strip()
        if not username:
            raise LeetCodeAuthError("LeetCode returned an empty username for session")
        if username.lower() != self.handle.lower():
            raise LeetCodeAuthError(
                "LeetCode session belongs to %r, expected %r"
                % (username, self.handle)
            )
        return username

    def fetch_submissions_page_graphql(
        self,
        offset: int = 0,
        limit: int = LEETCODE_DEFAULT_PAGE_SIZE,
        last_key: str = "",
    ) -> Tuple[List[Dict[str, Any]], bool, str]:
        """Fetch one page of submission metadata via GraphQL ``submissionList``."""
        query = (
            "query submissionList($offset: Int!, $limit: Int!, $lastKey: String) { "
            "submissionList(offset: $offset, limit: $limit, lastKey: $lastKey) { "
            "hasNext lastKey submissions { "
            "id title titleSlug statusDisplay lang timestamp url "
            "} } }"
        )
        body = json.dumps(
            {
                "query": query,
                "variables": {"offset": offset, "limit": limit, "lastKey": last_key},
            }
        ).encode("utf-8")
        payload = self._request_json(LEETCODE_GRAPHQL_URL, data=body, is_graphql=True)
        if payload.get("errors"):
            raise LeetCodeAPIError(
                "LeetCode GraphQL error: %s"
                % self._redact(_short(payload.get("errors")))
            )
        listing = (payload.get("data") or {}).get("submissionList") or {}
        raw_items = listing.get("submissions") or []
        if not isinstance(raw_items, list):
            raise LeetCodeAPIError("Unexpected GraphQL submissionList payload")
        items: List[Dict[str, Any]] = []
        for item in raw_items:
            if not isinstance(item, dict):
                continue
            ts = item.get("timestamp")
            if isinstance(ts, str) and ts.isdigit():
                ts = int(ts)
            items.append(
                {
                    "id": item.get("id"),
                    "title": item.get("title"),
                    "title_slug": item.get("titleSlug"),
                    "status_display": item.get("statusDisplay"),
                    "lang": item.get("lang"),
                    "timestamp": ts,
                    "url": item.get("url"),
                }
            )
        return items, bool(listing.get("hasNext")), str(listing.get("lastKey") or "")

    def fetch_submission_code_graphql(self, submission_id: str) -> Optional[str]:
        """Fetch source code for one submission via GraphQL ``submissionDetails``."""
        numeric_id = _int_id(submission_id)
        if numeric_id is None:
            return None
        query = (
            "query submissionDetails($submissionId: Int!) { "
            "submissionDetails(submissionId: $submissionId) { code } }"
        )
        body = json.dumps(
            {"query": query, "variables": {"submissionId": numeric_id}}
        ).encode("utf-8")
        payload = self._request_json(LEETCODE_GRAPHQL_URL, data=body, is_graphql=True)
        if payload.get("errors"):
            return None
        details = (payload.get("data") or {}).get("submissionDetails") or {}
        code = details.get("code")
        return code if isinstance(code, str) else None

    def fetch_submissions_page(
        self,
        offset: int = 0,
        limit: int = LEETCODE_DEFAULT_PAGE_SIZE,
        last_key: str = "",
    ) -> Tuple[List[Dict[str, Any]], bool, str]:
        """
        Fetch one page of submissions from ``/api/submissions/`` with automatic
        fallback to GraphQL ``submissionList`` if Cloudflare blocks REST.

        Returns ``(submissions, has_next, next_last_key)``.
        """
        if offset < 0:
            raise ValueError("offset must be non-negative")
        if limit <= 0:
            raise ValueError("limit must be positive")
        if self._use_graphql:
            return self.fetch_submissions_page_graphql(
                offset=offset, limit=limit, last_key=last_key
            )
        params: Dict[str, Any] = {"offset": offset, "limit": limit}
        if last_key:
            params["lastkey"] = last_key
        url = "%s?%s" % (LEETCODE_SUBMISSIONS_URL, urllib.parse.urlencode(params))
        try:
            payload = self._request_json(url)
        except LeetCodeCloudflareError:
            self._use_graphql = True
            return self.fetch_submissions_page_graphql(
                offset=offset, limit=limit, last_key=last_key
            )
        dump = payload.get("submissions_dump")
        if dump is None:
            dump = []
        if not isinstance(dump, list):
            raise LeetCodeAPIError("Unexpected submissions_dump payload")
        items = [item for item in dump if isinstance(item, dict)]
        has_next = bool(payload.get("has_next"))
        next_key = str(payload.get("last_key") or "")
        return items, has_next, next_key


class LocalExportClient:
    """Offline LeetCode client backed by a browser-exported JSON file."""

    def __init__(self, handle: str, export_path: Path) -> None:
        self.handle = (handle or "").strip()
        if not self.handle:
            raise ValueError("A LeetCode username/handle is required")
        self._use_graphql = False
        path = Path(export_path).expanduser()
        if not path.is_file():
            raise LeetCodeAPIError("LeetCode export file not found: %s" % path)
        try:
            payload = json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError) as error:
            raise LeetCodeAPIError(
                "Cannot read LeetCode export JSON: %s" % type(error).__name__
            ) from None

        if isinstance(payload, list):
            self._file_handle = None
            raw_items = payload
        elif isinstance(payload, dict):
            self._file_handle = payload.get("handle")
            raw_items = payload.get("submissions")
        else:
            raise LeetCodeAPIError("Unexpected LeetCode export JSON format")

        if not isinstance(raw_items, list):
            raise LeetCodeAPIError("LeetCode export JSON is missing submissions list")
        self._items = [item for item in raw_items if isinstance(item, dict)]

    def verify_handle(self) -> str:
        if (
            isinstance(self._file_handle, str)
            and self._file_handle.strip()
            and self._file_handle.strip().lower() != self.handle.lower()
        ):
            raise LeetCodeAuthError(
                "LeetCode export belongs to %r, expected %r"
                % (self._file_handle.strip(), self.handle)
            )
        return self.handle

    def fetch_submissions_page(
        self,
        offset: int = 0,
        limit: int = LEETCODE_DEFAULT_PAGE_SIZE,
        last_key: str = "",
    ) -> Tuple[List[Dict[str, Any]], bool, str]:
        del last_key
        if offset < 0:
            raise ValueError("offset must be non-negative")
        if limit <= 0:
            raise ValueError("limit must be positive")
        batch = self._items[offset : offset + limit]
        has_next = (offset + limit) < len(self._items)
        return batch, has_next, ""


def iter_submission_pages(
    client: LeetCodeClient,
    max_pages: int = 0,
    page_size: int = LEETCODE_DEFAULT_PAGE_SIZE,
    stop_at_submission_id: Optional[int] = None,
) -> Iterator[Tuple[int, List[Dict[str, Any]]]]:
    """
    Iterate LeetCode submission pages from newest to oldest.

    ``max_pages`` of 0 means no page limit. When ``stop_at_submission_id`` is
    set, iteration stops after the first page whose submission IDs are all at
    or below the checkpoint.
    """
    offset = 0
    last_key = ""
    pages = 0
    while True:
        if max_pages and pages >= max_pages:
            return
        batch, has_next, next_key = client.fetch_submissions_page(
            offset=offset, limit=page_size, last_key=last_key
        )
        yield offset, batch
        pages += 1
        if not has_next or not batch:
            return
        if stop_at_submission_id is not None:
            numeric = [
                value
                for value in (_int_id(item.get("id")) for item in batch)
                if value is not None
            ]
            if numeric and max(numeric) <= stop_at_submission_id:
                return
        offset += len(batch)
        last_key = next_key


def is_accepted(raw: Dict[str, Any]) -> bool:
    """A submission is accepted only when status_display is exactly ``Accepted``."""
    return raw.get("status_display") == "Accepted"


def has_source(raw: Dict[str, Any]) -> bool:
    code = raw.get("code")
    return isinstance(code, str) and bool(code)


@dataclass
class ParsedLeetCodeSubmission:
    """Result of normalizing one raw LeetCode submission."""

    submission_id: str
    metadata: Optional[SubmissionMetadata] = None
    source: str = field(default="", repr=False)
    skip_reason: Optional[str] = None


def parse_submission(
    raw: Dict[str, Any],
    handle: str,
    retrieved_at: str,
    repo_root: Path,
) -> ParsedLeetCodeSubmission:
    """Normalize one raw LeetCode submission into archive metadata + source."""
    submission_id = str(raw.get("id") or "").strip()
    if not submission_id:
        return ParsedLeetCodeSubmission(
            submission_id="", skip_reason="invalid_submission_id"
        )

    code = raw.get("code")
    if not isinstance(code, str) or not code:
        return ParsedLeetCodeSubmission(
            submission_id=submission_id, skip_reason="missing_source"
        )

    title_slug = str(raw.get("title_slug") or "").strip()
    if not title_slug:
        return ParsedLeetCodeSubmission(
            submission_id=submission_id, skip_reason="missing_problem_id"
        )

    language = str(raw.get("lang") or "").strip()
    extension = extension_for_language(language)
    if extension is None:
        return ParsedLeetCodeSubmission(
            submission_id=submission_id, skip_reason="unsupported_language"
        )

    path = build_submission_path(
        platform="leetcode",
        problem_id=title_slug,
        submission_id=submission_id,
        extension=extension,
        repo_root=repo_root,
    )

    title = raw.get("title")
    title = str(title).strip() if title else None
    raw_url = str(raw.get("url") or "").strip()
    if raw_url.startswith("/"):
        submission_url = LEETCODE_BASE_URL + raw_url
    elif raw_url.startswith("http"):
        submission_url = raw_url
    else:
        submission_url = "%s/submissions/detail/%s/" % (
            LEETCODE_BASE_URL,
            submission_id,
        )

    metadata = SubmissionMetadata(
        platform="leetcode",
        account_handle=handle,
        submission_id=submission_id,
        problem_id=title_slug,
        language=language,
        verdict=str(raw.get("status_display") or ""),
        source_path=relative_path(path, repo_root),
        source_sha256=hashlib.sha256(code.encode("utf-8")).hexdigest(),
        import_method=LEETCODE_IMPORT_METHOD,
        retrieved_at=retrieved_at,
        problem_title=title,
        submitted_at=_iso_timestamp(raw.get("timestamp")),
        problem_url="%s/problems/%s/" % (LEETCODE_BASE_URL, title_slug),
        submission_url=submission_url,
    )
    return ParsedLeetCodeSubmission(
        submission_id=submission_id, metadata=metadata, source=code
    )


def _problem_id_hint(raw: Dict[str, Any]) -> Optional[str]:
    slug = str(raw.get("title_slug") or "").strip()
    return slug or None


def _language_hint(raw: Dict[str, Any]) -> Optional[str]:
    lang = str(raw.get("lang") or "").strip()
    return lang or None


def run_leetcode_import(
    handle: str,
    client: LeetCodeClient,
    repo_root: Path,
    manifest_dir: Path,
    dry_run: bool = False,
    max_pages: int = 0,
    page_size: int = LEETCODE_DEFAULT_PAGE_SIZE,
    full_rescan: bool = False,
    now: Optional[datetime] = None,
) -> ImportReport:
    """
    Run one LeetCode submission import (or dry run) and return counters.

    Writes accepted submissions to ``submissions/leetcode/<slug>/<id>.<ext>``
    and persists metadata to ``data/submissions/leetcode.json``.
    """
    if max_pages < 0:
        raise ValueError("max_pages must be zero or positive")
    if page_size <= 0:
        raise ValueError("page_size must be positive")

    platform = "leetcode"
    repo_root = Path(repo_root)
    manifest_dir = Path(manifest_dir)
    manifest_file = manifest_path(manifest_dir, platform)
    now_utc = now or datetime.now(timezone.utc)
    if now_utc.tzinfo is None:
        now_utc = now_utc.replace(tzinfo=timezone.utc)
    retrieved_at = _iso_now(now_utc)

    if manifest_file.exists():
        manifest = load_manifest(manifest_file, platform)
        stored_handle = manifest.get("account_handle")
        if stored_handle and str(stored_handle).lower() != handle.lower():
            raise ManifestError(
                "Manifest %s belongs to handle %r, expected %r"
                % (manifest_file, stored_handle, handle)
            )
    else:
        manifest = empty_manifest(platform, handle, now_utc)

    known_ids: Set[str] = existing_submission_ids(manifest)
    manifest_by_id = {
        str(entry.get("submission_id")): entry
        for entry in manifest.get("submissions", [])
        if entry.get("submission_id") is not None
    }
    checkpoint_before = highest_submission_id(manifest)
    history_complete = is_history_complete(manifest)
    unresolved = unresolved_submissions(manifest)

    incremental = (
        checkpoint_before is not None and history_complete and not full_rescan
    )
    mode = "incremental" if incremental else "full"
    stop_at = checkpoint_before if incremental else None

    report = ImportReport(
        platform=platform,
        account_handle=handle,
        dry_run=dry_run,
        mode=mode,
        checkpoint_before=checkpoint_before,
        checkpoint_after=checkpoint_before,
        unresolved_before=len(unresolved),
    )

    client.verify_handle()

    seen_ids: Set[str] = set()
    new_entries: List[SubmissionMetadata] = []
    adopted_entries: List[SubmissionMetadata] = []
    pending_unresolved: Dict[str, Dict[str, Any]] = {}
    resolved_ids: Set[str] = set()
    reached_end = False

    def note_unresolved(raw: Dict[str, Any], reason: str) -> None:
        submission_id = str(raw.get("id") or "").strip()
        if not submission_id:
            return
        entry: Dict[str, Any] = {"reason": reason}
        problem_id = _problem_id_hint(raw)
        language = _language_hint(raw)
        if problem_id:
            entry["problem_id"] = problem_id
        if language:
            entry["language"] = language
        pending_unresolved[submission_id] = entry

    for _offset, batch in iter_submission_pages(
        client,
        max_pages=max_pages,
        page_size=page_size,
        stop_at_submission_id=stop_at,
    ):
        report.pages_fetched += 1
        report.submissions_seen += len(batch)
        if len(batch) < page_size:
            reached_end = True

        for raw in batch:
            submission_id = str(raw.get("id") or "").strip()
            if not submission_id:
                report.invalid_submission_id += 1
                continue
            if not is_accepted(raw):
                report.rejected += 1
                continue

            report.accepted += 1

            if submission_id in known_ids:
                resolved_ids.add(submission_id)
                archived = manifest_by_id.get(submission_id) or {}
                incoming = raw.get("code")
                incoming_hash = (
                    hashlib.sha256(incoming.encode("utf-8")).hexdigest()
                    if isinstance(incoming, str) and incoming
                    else None
                )
                recorded_hash = archived.get("source_sha256")
                archived_path = repo_root / str(archived.get("source_path") or "")
                try:
                    actual_hash = (
                        hashlib.sha256(archived_path.read_bytes()).hexdigest()
                        if archived_path.is_file()
                        else None
                    )
                except OSError:
                    actual_hash = None

                if recorded_hash and actual_hash and recorded_hash != actual_hash:
                    report.integrity_failures += 1
                    report.collisions += 1
                    report.errors.append(
                        "Submission %s archive hash does not match its manifest record"
                        % submission_id
                    )
                elif (
                    incoming_hash
                    and recorded_hash
                    and actual_hash
                    and incoming_hash == recorded_hash == actual_hash
                ):
                    report.existing += 1
                    report.confirmed_duplicates += 1
                elif incoming_hash is None:
                    report.existing += 1
                else:
                    report.collisions += 1
                    report.errors.append(
                        "Submission %s conflicts with its archived content"
                        % submission_id
                    )
                continue

            if submission_id in seen_ids:
                report.duplicates += 1
                continue
            seen_ids.add(submission_id)

            if not has_source(raw) and getattr(client, "_use_graphql", False):
                fetched_code = client.fetch_submission_code_graphql(submission_id)
                if fetched_code:
                    raw["code"] = fetched_code

            try:
                parsed = parse_submission(raw, handle, retrieved_at, repo_root)
            except (OSError, ValueError) as error:
                report.retrieval_failures += 1
                report.errors.append(
                    "Submission %s could not be normalized (%s)"
                    % (submission_id, type(error).__name__)
                )
                continue

            if parsed.skip_reason == "missing_source":
                report.missing_source += 1
                note_unresolved(raw, "missing_source")
                continue
            if parsed.skip_reason == "unsupported_language":
                report.unsupported_language += 1
                note_unresolved(raw, "unsupported_language")
                continue
            if parsed.skip_reason == "missing_problem_id":
                report.missing_problem_id += 1
                note_unresolved(raw, "missing_problem_id")
                continue
            if parsed.skip_reason == "invalid_submission_id" or parsed.metadata is None:
                report.invalid_submission_id += 1
                note_unresolved(raw, "invalid_submission_id")
                continue

            metadata = parsed.metadata
            target = repo_root / metadata.source_path

            if target.exists():
                try:
                    existing_digest = hashlib.sha256(target.read_bytes()).hexdigest()
                except OSError:
                    report.retrieval_failures += 1
                    report.errors.append(
                        "Submission %s target could not be inspected" % submission_id
                    )
                    continue
                if existing_digest == metadata.source_sha256:
                    adopted_entries.append(metadata)
                    report.existing += 1
                    resolved_ids.add(submission_id)
                else:
                    report.collisions += 1
                    note_unresolved(raw, "collision")
                    report.errors.append(
                        "Submission %s collides with an existing file; left untouched"
                        % submission_id
                    )
                continue

            if dry_run:
                report.importable += 1
                continue

            target.parent.mkdir(parents=True, exist_ok=True)
            with open(target, "w", encoding="utf-8", newline="") as handle_out:
                handle_out.write(parsed.source)

            written_digest = hashlib.sha256(target.read_bytes()).hexdigest()
            if written_digest != metadata.source_sha256:
                report.integrity_failures += 1
                try:
                    target.unlink()
                except OSError:
                    pass
                raise LeetCodeError(
                    "Integrity check failed for submission %s" % submission_id
                )

            new_entries.append(metadata)
            resolved_ids.add(submission_id)
            report.imported += 1

    history_complete_after = history_complete or reached_end
    report.reached_history_end = history_complete_after

    archived_ids = set(known_ids)
    archived_ids.update(entry.submission_id for entry in new_entries)
    archived_ids.update(entry.submission_id for entry in adopted_entries)
    numeric_ids = []
    for value in archived_ids:
        parsed_id = _int_id(value)
        if parsed_id is not None:
            numeric_ids.append(parsed_id)
    checkpoint_after = max(numeric_ids) if numeric_ids else checkpoint_before

    unresolved_changed = False
    for submission_id in sorted(resolved_ids):
        if unresolved.pop(submission_id, None) is not None:
            unresolved_changed = True
            report.unresolved_resolved += 1

    for submission_id, info in sorted(pending_unresolved.items()):
        existing_entry = unresolved.get(submission_id) or {}
        entry: Dict[str, Any] = {
            "reason": info["reason"],
            "attempts": int(existing_entry.get("attempts") or 0) + 1,
            "last_attempt": retrieved_at,
        }
        if info.get("problem_id"):
            entry["problem_id"] = info["problem_id"]
        if info.get("language"):
            entry["language"] = info["language"]
        if entry != existing_entry:
            unresolved_changed = True
        unresolved[submission_id] = entry

    report.unresolved_recorded = len(pending_unresolved)
    report.unresolved_total = len(unresolved)
    report.full_history_completed = reached_end

    if dry_run:
        return report

    report.checkpoint_after = checkpoint_after
    sync_changed = (
        checkpoint_after != checkpoint_before
        or history_complete_after != history_complete
    )
    if new_entries or adopted_entries or sync_changed or unresolved_changed:
        merged = merge_submissions(manifest, list(new_entries) + list(adopted_entries))
        merged = update_unresolved(merged, unresolved)
        updated = update_sync_state(
            merged,
            checkpoint=checkpoint_after,
            history_complete=history_complete_after,
            now=now_utc,
            full_scan_completed=reached_end,
        )
        save_manifest(updated, manifest_file)

    return report
