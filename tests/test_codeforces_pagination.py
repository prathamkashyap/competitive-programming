"""
Regression tests for the Codeforces user.status pagination boundary.

Internal offsets remain zero-based; the outgoing API parameter is one-based.
All HTTP responses are synthetic.
"""

import json
import unittest
import urllib.parse

from scripts.import_submissions.codeforces import CodeforcesClient, iter_status_pages

PAGE_SIZE = 100


class FakeResponse:
    def __init__(self, payload):
        self._payload = payload

    def read(self):
        return json.dumps(self._payload).encode("utf-8")

    def __enter__(self):
        return self

    def __exit__(self, *args):
        return False


class PagedOpener:
    """Return synthetic user.status pages and capture request URLs."""

    def __init__(self, pages):
        self.pages = pages
        self.urls = []

    def __call__(self, url, timeout=None):
        self.urls.append(url)
        index = len(self.urls) - 1
        page = self.pages[index] if index < len(self.pages) else []
        return FakeResponse({"status": "OK", "result": page})

    def from_values(self):
        return [
            int(dict(urllib.parse.parse_qsl(urllib.parse.urlparse(url).query))["from"])
            for url in self.urls
        ]


def submission(submission_id):
    return {
        "id": submission_id,
        "verdict": "OK",
        "creationTimeSeconds": 1704100000,
        "programmingLanguage": "GNU C++17",
        "problem": {"contestId": 1701, "index": "A", "name": "Synthetic"},
        "source": "int main() { return 0; }\n",
    }


def make_client(opener):
    return CodeforcesClient(
        "prathamkashyap",
        opener=opener,
        sleep=lambda _: None,
        clock=lambda: 0.0,
        max_retries=0,
    )


class TestCodeforcesPaginationBoundary(unittest.TestCase):
    def test_internal_offset_zero_sends_from_one(self):
        opener = PagedOpener([[]])
        make_client(opener).fetch_status_page(0, PAGE_SIZE)
        self.assertEqual(opener.from_values(), [1])

    def test_internal_offset_ten_sends_from_eleven(self):
        opener = PagedOpener([[]])
        make_client(opener).fetch_status_page(10, PAGE_SIZE)
        self.assertEqual(opener.from_values(), [11])

    def test_consecutive_pages_use_one_based_offsets(self):
        pages = [
            [submission(1000 - i) for i in range(PAGE_SIZE)],
            [submission(900 - i) for i in range(PAGE_SIZE)],
            [submission(800)],
        ]
        opener = PagedOpener(pages)
        client = make_client(opener)

        yielded_offsets = [offset for offset, _ in iter_status_pages(client, page_size=PAGE_SIZE)]

        self.assertEqual(yielded_offsets, [0, 100, 200])
        self.assertEqual(opener.from_values(), [1, 101, 201])

    def test_one_based_windows_are_contiguous(self):
        pages = [
            [submission(1000 - i) for i in range(PAGE_SIZE)],
            [submission(900 - i) for i in range(PAGE_SIZE)],
            [submission(800)],
        ]
        opener = PagedOpener(pages)
        list(iter_status_pages(make_client(opener), page_size=PAGE_SIZE))

        froms = opener.from_values()
        for current, following in zip(froms, froms[1:]):
            self.assertEqual(following, current + PAGE_SIZE)
            self.assertEqual(current + PAGE_SIZE - 1, following - 1)

    def test_negative_internal_offset_is_still_rejected(self):
        opener = PagedOpener([[]])
        with self.assertRaises(ValueError):
            make_client(opener).fetch_status_page(-1, PAGE_SIZE)
        self.assertEqual(opener.urls, [])

    def test_unauthenticated_request_also_uses_one_based_from(self):
        opener = PagedOpener([[]])
        make_client(opener).fetch_status_page(0, PAGE_SIZE)
        params = dict(urllib.parse.parse_qsl(urllib.parse.urlparse(opener.urls[0]).query))
        self.assertEqual(params["from"], "1")
        self.assertNotIn("apiKey", params)
        self.assertNotIn("time", params)


if __name__ == "__main__":
    unittest.main()
