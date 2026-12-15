"""
-------------------------------------------------------
Problem 1. Two Sum

Approach : Hash Map
Pattern  : Arrays, Hashing

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
For each number x, search for target - x in the map.
If found, return both indices.
Otherwise, store x and its index.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def twoSum(self, nums: List[int], target: int) -> List[int]:
        seen = {}

        for i, x in enumerate(nums):
            complement = target - x

            if complement in seen:
                return [seen[complement], i]

            seen[x] = i

        return []