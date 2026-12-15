"""
-------------------------------------------------------
Problem 3942. Minimum Operations to Sort a Permutation

Approach : Greedy + Case Analysis
Pattern  : Arrays, Cyclic Traversal

Time      : O(n)
Aux Space : O(1)

Key Insight:
Only rotations of the original array and its reversal
are reachable.

Check whether traversing from 0 in either cyclic
direction produces increasing values.

-------------------------------------------------------
"""

from typing import List


class Solution:
    def minOperations(self, nums: List[int]) -> int:
        n = len(nums)
        zero = nums.index(0)

        def check(step: int) -> bool:
            for i in range(1, n):
                prev = (zero + (i - 1) * step) % n
                curr = (zero + i * step) % n

                if nums[prev] > nums[curr]:
                    return False

            return True

        ans = 2 * n + 5

        if check(1):
            ans = min(ans, zero)
            ans = min(ans, n - zero + 2)

        if check(-1):
            ans = min(ans, zero + 2)
            ans = min(ans, n - zero)

        return -1 if ans == 2 * n + 5 else ans