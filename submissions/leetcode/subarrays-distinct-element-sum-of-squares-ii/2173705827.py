"""
-------------------------------------------------------
Problem 2916. Subarrays Distinct Element Sum of Squares II

Approach : Lazy Propagation Segment Tree
Pattern  : Arrays, Hashing, Range Updates

Time      : O(n log n) expected
Aux Space : O(n)

Key Insight:
For each right endpoint i, increase the distinct count
of subarrays whose starting index is greater than the
previous occurrence of nums[i].

Maintain the sum and sum of squares of these counts
using lazy propagation.

If each value increases by x:
    newSum   = sum + x * len
    newSqSum = sqSum + 2*x*sum + x*x*len

-------------------------------------------------------
"""

from typing import List

MOD = 10**9 + 7


class SegmentTree:
    def __init__(self, n: int):
        self.n = n
        self.sum = [0] * (4 * n)
        self.sq_sum = [0] * (4 * n)
        self.lazy = [0] * (4 * n)

    def _apply(self, node: int, left: int, right: int, value: int):
        length = right - left + 1
        old_sum = self.sum[node]

        self.sq_sum[node] = (
            self.sq_sum[node]
            + 2 * value * old_sum
            + value * value * length
        ) % MOD

        self.sum[node] = (old_sum + value * length) % MOD
        self.lazy[node] += value

    def _push(self, node: int, left: int, right: int):
        if self.lazy[node] == 0 or left == right:
            return

        mid = (left + right) // 2
        value = self.lazy[node]

        self._apply(node * 2, left, mid, value)
        self._apply(node * 2 + 1, mid + 1, right, value)

        self.lazy[node] = 0

    def _update(
        self, node: int, left: int, right: int,
        ql: int, qr: int
    ):
        if qr < left or right < ql:
            return

        if ql <= left and right <= qr:
            self._apply(node, left, right, 1)
            return

        self._push(node, left, right)

        mid = (left + right) // 2

        self._update(node * 2, left, mid, ql, qr)
        self._update(node * 2 + 1, mid + 1, right, ql, qr)

        self.sum[node] = (
            self.sum[node * 2] + self.sum[node * 2 + 1]
        ) % MOD

        self.sq_sum[node] = (
            self.sq_sum[node * 2] + self.sq_sum[node * 2 + 1]
        ) % MOD

    def add_range(self, left: int, right: int):
        if left <= right:
            self._update(1, 0, self.n - 1, left, right)

    def get_square_sum(self) -> int:
        return self.sq_sum[1]


class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        n = len(nums)
        ans = 0

        last_seen = {}
        tree = SegmentTree(n)

        for i, value in enumerate(nums):
            prev = last_seen.get(value, -1)

            tree.add_range(prev + 1, i)

            last_seen[value] = i

            ans = (ans + tree.get_square_sum()) % MOD

        return ans