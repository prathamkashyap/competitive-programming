"""
-------------------------------------------------------
Problem 2913. Subarrays Distinct Element Sum of Squares I

Approach : Enumeration + Hash Set
Pattern  : Arrays, Hashing

Time      : O(n^2) expected
Aux Space : O(n)

Key Insight:
Fix the starting index i and extend the subarray
one element at a time.

The set maintains distinct elements in nums[i...j].
Add the square of the set size to the answer.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        n = len(nums)
        ans = 0

        for i in range(n):
            distinct = set()

            for j in range(i, n):
                distinct.add(nums[j])
                count = len(distinct)
                ans += count * count

        return ans