"""
-------------------------------------------------------
Problem : 347. Top K Frequent Elements
Approach: Hash Map + Bucket Sort
Pattern : Frequency Counting

Time      : O(n)
Aux Space : O(n)

Key Insight:
Bucket index represents the frequency of an element.
Traverse buckets in descending order to collect the
k most frequent elements.
-------------------------------------------------------
"""

from typing import List
from collections import Counter


class Solution:
    def topKFrequent(self, nums: List[int], k: int) -> List[int]:
        freq = Counter(nums)

        buckets = [[] for _ in range(len(nums) + 1)]

        for num, count in freq.items():
            buckets[count].append(num)

        result = []

        for i in range(len(nums), 0, -1):
            for num in buckets[i]:
                result.append(num)

                if len(result) == k:
                    return result

        return result