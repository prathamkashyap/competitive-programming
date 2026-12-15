"""
-------------------------------------------------------
Problem 300. Longest Increasing Subsequence

Approach : Greedy + Binary Search
Pattern  : LIS, Patience Sorting

Time      : O(n log n)
Aux Space : O(n)
Output    : Length of the LIS

Key Insight:
tails[i] stores the smallest possible tail of an
increasing subsequence of length i + 1.

Use bisect_left to find the first element >= x.
Replace it, or append x if no such element exists.

-------------------------------------------------------
"""

from typing import List
from bisect import bisect_left

class Solution:
    def lengthOfLIS(self, nums: List[int]) -> int:
        tails = []

        for x in nums:
            i = bisect_left(tails, x)

            if i == len(tails):
                tails.append(x)
            else:
                tails[i] = x

        return len(tails)