"""
-------------------------------------------------------
Problem 2089. Find Target Indices After Sorting Array

Approach : Counting
Pattern  : Arrays

Time      : O(n)
Aux Space : O(1), excluding output

Key Insight:
Elements smaller than target appear before it after
sorting. Equal elements occupy consecutive indices.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def targetIndices(self, nums: List[int], target: int) -> List[int]:
        less = 0
        equal = 0

        for x in nums:
            if x < target:
                less += 1
            elif x == target:
                equal += 1

        return list(range(less, less + equal))