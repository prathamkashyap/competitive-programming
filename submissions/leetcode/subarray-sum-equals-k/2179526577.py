"""
-------------------------------------------------------
Problem 560. Subarray Sum Equals K

Approach : Prefix Sum + Hash Map
Pattern  : Arrays, Prefix Sum, Hashing

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
If prefix is the current prefix sum, the number of
subarrays ending here with sum k equals the frequency
of (prefix - k) among previously seen prefix sums.

Initialize freq[0] = 1.

-------------------------------------------------------
"""

from typing import List
from collections import defaultdict

class Solution:
    def subarraySum(self, nums: List[int], k: int) -> int:
        freq = defaultdict(int)
        freq[0] = 1

        prefix = 0
        count = 0

        for x in nums:
            prefix += x

            count += freq[prefix - k]
            freq[prefix] += 1

        return count