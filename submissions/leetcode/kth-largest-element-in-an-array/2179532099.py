"""
-------------------------------------------------------
Problem 215. Kth Largest Element in an Array

Approach : Randomized Quickselect
Pattern  : Arrays, Partitioning

Time      : O(n) expected, O(n^2) worst case
Aux Space : O(1)

Key Insight:
The kth largest element is at index n - k
in ascending sorted order.

Use three-way partitioning and search only the
partition containing the target index.

-------------------------------------------------------
"""

import random
from typing import List


class Solution:
    def findKthLargest(self, nums: List[int], k: int) -> int:
        target = len(nums) - k
        left = 0
        right = len(nums) - 1

        while left <= right:
            pivot = nums[random.randint(left, right)]

            lt = left
            i = left
            gt = right

            while i <= gt:
                if nums[i] < pivot:
                    nums[lt], nums[i] = nums[i], nums[lt]
                    lt += 1
                    i += 1
                elif nums[i] > pivot:
                    nums[i], nums[gt] = nums[gt], nums[i]
                    gt -= 1
                else:
                    i += 1

            if target < lt:
                right = lt - 1
            elif target > gt:
                left = gt + 1
            else:
                return pivot

        return -1