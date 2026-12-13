"""
Regression tests for Codeforces API request signing.

All HTTP responses are synthetic; no request leaves the process.
"""

import hashlib
import io
import json
import unittest
import urllib.error
import urllib.parse

from scripts.import_submissions.codeforces import (
    CodeforcesAPIError,
    CodeforcesClient,
)

API_KEY = "test-api-key-123"
API_SECRET = "test-api-secret-456"


class FakeResponse:
    def __init__(self, payload):
        self._payload = payload

    def read(self):
        return json.dumps(self._payload).encode("utf-8")

    def __enter__(self):
        return self

    def __exit__(self, *args):
        return False


class CapturingOpener:
    def __init__(self, payload=None):
        self.urls = []
        self.payload = payload or {"status": "OK", "result": []}

    def __call__(self, url, timeout=None):
        self.urls.append(url)
        return FakeResponse(self.payload)


def parse_params(url):
    return dict(urllib.parse.parse_qsl(urllib.parse.urlparse(url).query))


def method_from_url(url):
    return urllib.parse.urlparse(url).path.rsplit("/", 1)[-1]


def signed_client(opener, timestamps):
    values = iter(timestamps)
    return CodeforcesClient(
        "prathamkashyap",
        api_key=API_KEY,
        api_secret=API_SECRET,
        opener=opener,
        sleep=lambda _: None,
        clock=lambda: 0.0,
        timestamp_fn=lambda: next(values),
        max_retries=0,
    )


class TestCodeforcesSigning(unittest.TestCase):
    def test_authenticated_url_has_required_parameters(self):
        opener = CapturingOpener()
        client = signed_client(opener, [1700000000])

        client.fetch_status_page(0, 10)

        params = parse_params(opener.urls[0])
        self.assertEqual(params["apiKey"], API_KEY)
        self.assertEqual(params["time"], "1700000000")
        self.assertIn("apiSig", params)
        self.assertIsInstance(int(params["time"]), int)

    def test_time_is_part_of_canonical_signed_string(self):
        opener = CapturingOpener()
        client = signed_client(opener, [1700000000])
        client.fetch_status_page(0, 10)

        url = opener.urls[0]
        params = parse_params(url)
        api_sig = params.pop("apiSig")
        rand = api_sig[:6]
        self.assertEqual(len(rand), 6)

        canonical = urllib.parse.urlencode(sorted(params.items()))
        payload = "%s/%s?%s#%s" % (rand, method_from_url(url), canonical, API_SECRET)
        expected = rand + hashlib.sha512(payload.encode("utf-8")).hexdigest()

        self.assertEqual(api_sig, expected)
        self.assertIn("time=", canonical)
        self.assertIn("apiKey=", canonical)

        without_time = dict(params)
        without_time.pop("time")
        canonical_without_time = urllib.parse.urlencode(sorted(without_time.items()))
        payload_without_time = "%s/%s?%s#%s" % (
            rand,
            method_from_url(url),
            canonical_without_time,
            API_SECRET,
        )
        wrong = rand + hashlib.sha512(payload_without_time.encode("utf-8")).hexdigest()
        self.assertNotEqual(api_sig, wrong)

    def test_deterministic_clock_is_used(self):
        opener = CapturingOpener()
        client = signed_client(opener, [1234567890])
        client.fetch_status_page(0, 10)
        self.assertEqual(parse_params(opener.urls[0])["time"], "1234567890")

    def test_new_timestamp_for_each_request(self):
        opener = CapturingOpener()
        client = signed_client(opener, [1700000000, 1700000005])

        client.fetch_status_page(0, 10)
        client.fetch_status_page(0, 10)

        times = [parse_params(url)["time"] for url in opener.urls]
        self.assertEqual(times, ["1700000000", "1700000005"])

    def test_unauthenticated_request_has_no_auth_parameters(self):
        opener = CapturingOpener()
        client = CodeforcesClient(
            "prathamkashyap",
            opener=opener,
            sleep=lambda _: None,
            clock=lambda: 0.0,
            max_retries=0,
        )
        client.fetch_status_page(0, 10)

        params = parse_params(opener.urls[0])
        self.assertNotIn("apiKey", params)
        self.assertNotIn("time", params)
        self.assertNotIn("apiSig", params)

    def _client_with_http_error(self, comment):
        body = json.dumps({"status": "FAILED", "comment": comment}).encode("utf-8")
        error = urllib.error.HTTPError(
            "https://codeforces.com/api/user.status",
            400,
            "Bad Request",
            {},
            io.BytesIO(body),
        )

        def opener(url, timeout=None):
            raise error

        return signed_client(opener, [1700000000])

    def test_http_error_comment_is_surfaced(self):
        client = self._client_with_http_error("Incorrect API key")
        with self.assertRaises(CodeforcesAPIError) as caught:
            client.fetch_status_page(0, 10)

        message = str(caught.exception)
        self.assertIn("Incorrect API key", message)
        self.assertIn("HTTP 400", message)
        self.assertNotIn(API_KEY, message)
        self.assertNotIn(API_SECRET, message)
        self.assertNotIn("apiSig", message)
        self.assertNotIn("https://codeforces.com/api/user.status?", message)

    def test_http_error_comment_redacts_credentials(self):
        client = self._client_with_http_error("bad key %s" % API_KEY)
        with self.assertRaises(CodeforcesAPIError) as caught:
            client.fetch_status_page(0, 10)

        message = str(caught.exception)
        self.assertNotIn(API_KEY, message)
        self.assertIn("[redacted]", message)


if __name__ == "__main__":
    unittest.main()
