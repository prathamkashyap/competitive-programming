"""
-------------------------------------------------------
Problem 128. Longest Consecutive Sequence

Approach : Hash Set
Pattern  : Arrays, Sequence Expansion

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
Start a sequence only if x - 1 is absent.
Extend it while consecutive elements exist.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def longestConsecutive(self, nums: List[int]) -> int:
        st = set(nums)
        longest = 0

        for x in st:
            # Start only at the beginning of a sequence.
            if x - 1 in st:
                continue

            current = x
            length = 1

            while current + 1 in st:
                current += 1
                length += 1

            longest = max(longest, length)

        return longest