"""
Codeforces submission source connector.

Uses the official Codeforces API (``user.status`` with ``includeSources``)
authenticated with a Codeforces API key. Source code is held in memory only
and is never embedded in metadata, reports, or error messages.
"""

import hashlib
import json
import secrets
import time
import urllib.error
import urllib.parse
import urllib.request
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Any, Callable, Dict, Iterator, List, Optional, Tuple

from .languages import extension_for_language
from .models import SubmissionMetadata
from .paths import build_submission_path, relative_path

CODEFORCES_API_BASE = "https://codeforces.com/api/"
CODEFORCES_RATE_LIMIT_SECONDS = 2.0
CODEFORCES_DEFAULT_PAGE_SIZE = 100
CODEFORCES_IMPORT_METHOD = "codeforces.api.user_status.include_sources"

_RETRYABLE_HTTP_CODES = {429, 500, 502, 503, 504}
_SOURCE_DENIAL_PHRASES = (
    "no access",
    "access denied",
    "not authorized",
    "unauthorized",
    "forbidden",
    "permission denied",
    "not allowed",
)
_RETRYABLE_API_PHRASES = (
    "limit exceeded",
    "too many requests",
    "try again later",
    "temporarily unavailable",
)


class CodeforcesError(Exception):
    """Base class for Codeforces connector errors."""


class CodeforcesAPIError(CodeforcesError):
    """Raised for a failed or malformed Codeforces API response."""


class CodeforcesAuthError(CodeforcesError):
    """Raised when the configured credentials or handle are invalid."""


class CodeforcesSourceAccessError(CodeforcesError):
    """Raised when Codeforces refuses source-code retrieval."""


class RateLimiter:
    """Enforce a minimum interval between API requests."""

    def __init__(
        self,
        min_interval: float = CODEFORCES_RATE_LIMIT_SECONDS,
        sleep: Callable[[float], None] = time.sleep,
        clock: Callable[[], float] = time.monotonic,
    ) -> None:
        self._min_interval = max(0.0, float(min_interval))
        self._sleep = sleep
        self._clock = clock
        self._last_request: Optional[float] = None

    def wait(self) -> None:
        now = self._clock()
        if self._last_request is not None:
            remaining = self._min_interval - (now - self._last_request)
            if remaining > 0:
                self._sleep(remaining)
                now = self._clock()
        self._last_request = now


def _short(value: object, limit: int = 200) -> str:
    text = " ".join(str(value or "").split())
    return text[:limit]


def _http_error_comment(error: urllib.error.HTTPError) -> str:
    try:
        payload = json.loads(error.read().decode("utf-8"))
        comment = payload.get("comment")
        return _short(comment)
    except Exception:
        return ""


def _int_id(value: Any) -> Optional[int]:
    try:
        return int(str(value))
    except (TypeError, ValueError):
        return None


def _is_source_denial(comment: str) -> bool:
    lowered = comment.lower()
    if any(phrase in lowered for phrase in _SOURCE_DENIAL_PHRASES):
        return True
    return "source" in lowered and any(
        token in lowered for token in ("access", "auth", "permission", "available", "own")
    )


class CodeforcesClient:
    """Minimal Codeforces API client with rate limiting and bounded retries."""

    def __init__(
        self,
        handle: str,
        api_key: Optional[str] = None,
        api_secret: Optional[str] = None,
        opener: Optional[Callable[..., Any]] = None,
        sleep: Callable[[float], None] = time.sleep,
        clock: Callable[[], float] = time.monotonic,
        rate_limit_seconds: float = CODEFORCES_RATE_LIMIT_SECONDS,
        max_retries: int = 3,
        initial_backoff: float = 2.0,
        backoff_factor: float = 2.0,
        timeout: float = 30.0,
        timestamp_fn: Callable[[], float] = time.time,
    ) -> None:
        self.handle = (handle or "").strip()
        if not self.handle:
            raise ValueError("A Codeforces handle is required")
        if bool(api_key) != bool(api_secret):
            raise ValueError("Both api_key and api_secret are required for signed requests")
        self._api_key = api_key
        self._api_secret = api_secret
        self._opener = opener or urllib.request.urlopen
        self._sleep = sleep
        self._timeout = timeout
        self._timestamp_fn = timestamp_fn
        self._max_retries = max(0, int(max_retries))
        self._initial_backoff = max(0.0, float(initial_backoff))
        self._backoff_factor = max(1.0, float(backoff_factor))
        self._rate_limiter = RateLimiter(rate_limit_seconds, sleep=sleep, clock=clock)

    def _redact(self, text: str) -> str:
        for secret in (self._api_key, self._api_secret):
            if secret:
                text = text.replace(secret, "[redacted]")
        return text

    def _build_url(self, method: str, params: Dict[str, Any]) -> str:
        query_params = {key: str(value) for key, value in params.items()}
        if self._api_key and self._api_secret:
            query_params["apiKey"] = self._api_key
            query_params["time"] = str(int(self._timestamp_fn()))
            query = urllib.parse.urlencode(sorted(query_params.items()))
            random_prefix = secrets.token_hex(3)
            payload = "%s/%s?%s#%s" % (random_prefix, method, query, self._api_secret)
            signature = random_prefix + hashlib.sha512(payload.encode("utf-8")).hexdigest()
            return "%s%s?%s&apiSig=%s" % (CODEFORCES_API_BASE, method, query, signature)
        query = urllib.parse.urlencode(sorted(query_params.items()))
        return "%s%s?%s" % (CODEFORCES_API_BASE, method, query)

    def _request(self, method: str, params: Dict[str, Any]) -> Any:
        url = self._build_url(method, params)
        delay = self._initial_backoff

        for attempt in range(self._max_retries + 1):
            self._rate_limiter.wait()
            try:
                with self._opener(url, timeout=self._timeout) as response:
                    raw = response.read()
                try:
                    payload = json.loads(raw.decode("utf-8"))
                except (UnicodeDecodeError, ValueError):
                    raise CodeforcesAPIError(
                        "Invalid JSON from Codeforces API for %s" % method
                    ) from None
                if not isinstance(payload, dict):
                    raise CodeforcesAPIError("Unexpected Codeforces API response for %s" % method)
                if payload.get("status") != "OK":
                    comment = self._redact(
                        _short(payload.get("comment") or "Unknown API error")
                    )
                    lowered = comment.lower()
                    if _is_source_denial(comment):
                        raise CodeforcesSourceAccessError(
                            "Codeforces refused source retrieval: %s" % comment
                        )
                    if (
                        any(phrase in lowered for phrase in _RETRYABLE_API_PHRASES)
                        and attempt < self._max_retries
                    ):
                        self._sleep(delay)
                        delay *= self._backoff_factor
                        continue
                    raise CodeforcesAPIError("Codeforces API error: %s" % comment)
                return payload.get("result")
            except urllib.error.HTTPError as error:
                comment = _http_error_comment(error)
                if _is_source_denial(comment):
                    raise CodeforcesSourceAccessError(
                        "Codeforces refused source retrieval (HTTP %s)" % error.code
                    ) from None
                if error.code in _RETRYABLE_HTTP_CODES and attempt < self._max_retries:
                    self._sleep(delay)
                    delay *= self._backoff_factor
                    continue
                detail = ": %s" % self._redact(comment) if comment else ""
                raise CodeforcesAPIError(
                    "Codeforces API HTTP %s for %s%s" % (error.code, method, detail)
                ) from None
            except (urllib.error.URLError, TimeoutError, ConnectionError):
                if attempt < self._max_retries:
                    self._sleep(delay)
                    delay *= self._backoff_factor
                    continue
                raise CodeforcesAPIError(
                    "Codeforces API network failure for %s" % method
                ) from None

        raise CodeforcesAPIError("Codeforces API request failed for %s" % method)

    def verify_handle(self) -> str:
        """Verify the handle resolves, returning the canonical handle."""
        result = self._request("user.info", {"handles": self.handle})
        if not isinstance(result, list) or not result or not isinstance(result[0], dict):
            raise CodeforcesAuthError("Codeforces returned no user for handle %s" % self.handle)
        returned = str(result[0].get("handle") or "")
        if returned.lower() != self.handle.lower():
            raise CodeforcesAuthError(
                "Codeforces returned handle %r for requested handle %r"
                % (returned, self.handle)
            )
        return returned

    def fetch_status_page(
        self,
        from_index: int,
        count: int = CODEFORCES_DEFAULT_PAGE_SIZE,
        include_sources: bool = True,
    ) -> List[Dict[str, Any]]:
        """
        Fetch one page of submissions for the configured handle.

        ``from_index`` stays zero-based internally; the Codeforces API requires
        a one-based ``from`` offset, so the translation happens here.
        """
        if from_index < 0:
            raise ValueError("from_index must be non-negative")
        if count <= 0:
            raise ValueError("count must be positive")
        params: Dict[str, Any] = {
            "handle": self.handle,
            "from": from_index + 1,
            "count": count,
        }
        if include_sources:
            params["includeSources"] = "true"
        result = self._request("user.status", params)
        if result is None:
            return []
        if not isinstance(result, list):
            raise CodeforcesAPIError("Unexpected user.status payload")
        return [item for item in result if isinstance(item, dict)]


def iter_status_pages(
    client: CodeforcesClient,
    max_pages: int = 0,
    page_size: int = CODEFORCES_DEFAULT_PAGE_SIZE,
    stop_at_submission_id: Optional[int] = None,
) -> Iterator[Tuple[int, List[Dict[str, Any]]]]:
    """
    Iterate Codeforces submission pages from newest to oldest.

    ``max_pages`` of 0 means no page limit. When ``stop_at_submission_id`` is
    set, iteration stops after the first page whose submission IDs are all at
    or below the checkpoint. Pagination is position-based, so the checkpoint is
    compared against submission IDs in each page rather than used as a ``from``
    offset.
    """
    from_index = 0
    pages = 0
    while True:
        if max_pages and pages >= max_pages:
            return
        batch = client.fetch_status_page(from_index, page_size)
        yield from_index, batch
        pages += 1
        if len(batch) < page_size:
            return
        if stop_at_submission_id is not None:
            page_ids = [_int_id(item.get("id")) for item in batch]
            numeric = [value for value in page_ids if value is not None]
            if numeric and max(numeric) <= stop_at_submission_id:
                return
        from_index += page_size


def is_accepted(raw: Dict[str, Any]) -> bool:
    """A submission is accepted only when the verdict is exactly ``OK``."""
    return raw.get("verdict") == "OK"


def has_source(raw: Dict[str, Any]) -> bool:
    source = raw.get("source")
    return isinstance(source, str) and bool(source)


@dataclass
class ParsedSubmission:
    """Result of normalizing one raw Codeforces submission."""

    submission_id: str
    metadata: Optional[SubmissionMetadata] = None
    source: str = field(default="", repr=False)
    skip_reason: Optional[str] = None


def _iso_timestamp(seconds: Any) -> Optional[str]:
    if not isinstance(seconds, (int, float)):
        return None
    try:
        return datetime.fromtimestamp(int(seconds), tz=timezone.utc).isoformat()
    except (OverflowError, OSError, ValueError):
        return None


def _contest_id(problem: Dict[str, Any], raw: Dict[str, Any]) -> Any:
    if problem.get("contestId") is not None:
        return problem.get("contestId")
    return raw.get("contestId")


def _problem_url(contest_id: Any, index: str) -> Optional[str]:
    if contest_id is None or not index:
        return None
    numeric = _int_id(contest_id)
    if numeric is not None and numeric >= 100000:
        return "https://codeforces.com/gym/%d/problem/%s" % (numeric, index)
    return "https://codeforces.com/problemset/problem/%s/%s" % (contest_id, index)


def _submission_url(contest_id: Any, submission_id: str) -> Optional[str]:
    if contest_id is None or not submission_id:
        return None
    numeric = _int_id(contest_id)
    if numeric is not None and numeric >= 100000:
        return "https://codeforces.com/gym/%d/submission/%s" % (numeric, submission_id)
    return "https://codeforces.com/contest/%s/submission/%s" % (contest_id, submission_id)


def parse_submission(
    raw: Dict[str, Any],
    handle: str,
    retrieved_at: str,
    repo_root: Path,
) -> ParsedSubmission:
    """
    Normalize one raw submission.

    Missing source, unknown language, and missing problem identifiers are
    reported through ``skip_reason`` instead of fabricating values.
    """
    submission_id = str(raw.get("id") or "").strip()
    if not submission_id:
        return ParsedSubmission(submission_id="", skip_reason="invalid_submission_id")

    source = raw.get("source")
    if not isinstance(source, str) or not source:
        return ParsedSubmission(submission_id=submission_id, skip_reason="missing_source")

    problem = raw.get("problem") if isinstance(raw.get("problem"), dict) else {}
    index = str(problem.get("index") or "").strip()
    contest_id = _contest_id(problem, raw)
    problemset = problem.get("problemsetName")

    if contest_id is not None and index:
        problem_id = "%s%s" % (contest_id, index)
    elif problemset and index:
        problem_id = "%s-%s" % (problemset, index)
    else:
        return ParsedSubmission(submission_id=submission_id, skip_reason="missing_problem_id")

    language = str(raw.get("programmingLanguage") or "").strip()
    extension = extension_for_language(language)
    if extension is None:
        return ParsedSubmission(submission_id=submission_id, skip_reason="unsupported_language")

    path = build_submission_path(
        platform="codeforces",
        problem_id=problem_id,
        submission_id=submission_id,
        extension=extension,
        repo_root=repo_root,
    )

    title = problem.get("name")
    title = str(title).strip() if title else None

    metadata = SubmissionMetadata(
        platform="codeforces",
        account_handle=handle,
        submission_id=submission_id,
        problem_id=problem_id,
        language=language,
        verdict=str(raw.get("verdict") or ""),
        source_path=relative_path(path, repo_root),
        source_sha256=hashlib.sha256(source.encode("utf-8")).hexdigest(),
        import_method=CODEFORCES_IMPORT_METHOD,
        retrieved_at=retrieved_at,
        problem_title=title,
        submitted_at=_iso_timestamp(raw.get("creationTimeSeconds")),
        problem_url=_problem_url(contest_id, index),
        submission_url=_submission_url(contest_id, submission_id),
    )
    return ParsedSubmission(submission_id=submission_id, metadata=metadata, source=source)
