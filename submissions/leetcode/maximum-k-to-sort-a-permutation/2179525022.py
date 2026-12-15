"""
-------------------------------------------------------
Problem 3644. Maximum K to Sort a Permutation

Approach : Bit Manipulation
Pattern  : Bitwise AND, Permutations

Time      : O(n)
Aux Space : O(1)

Key Insight:
For every misplaced element, k must be a subset
of its set bits.

AND all elements where nums[i] != i to obtain
the maximum valid k.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def sortPermutation(self, nums: List[int]) -> int:
        ans = -1

        for i, x in enumerate(nums):
            if x != i:
                ans &= x

        return max(ans, 0)