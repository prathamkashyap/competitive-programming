"""
-------------------------------------------------------
Problem 34. Find First and Last Position of Element in
Sorted Array

Approach : Binary Search
Pattern  : Lower Bound, Upper Bound

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Use two binary searches:

1. lower_bound -> first index where nums[i] >= target
2. upper_bound -> first index where nums[i] > target

If lower_bound does not point to target, return [-1, -1].

Otherwise:
    first = lower_bound
    last  = upper_bound - 1

-------------------------------------------------------
"""

class Solution:
    def lower_bound(self, nums: list[int], target: int) -> int:
        left = 0
        right = len(nums)

        while left < right:
            mid = left + (right - left) // 2

            if nums[mid] < target:
                left = mid + 1
            else:
                right = mid

        return left

    def upper_bound(self, nums: list[int], target: int) -> int:
        left = 0
        right = len(nums)

        while left < right:
            mid = left + (right - left) // 2

            if nums[mid] <= target:
                left = mid + 1
            else:
                right = mid

        return left

    def searchRange(self, nums: list[int], target: int) -> list[int]:
        first = self.lower_bound(nums, target)

        if first == len(nums) or nums[first] != target:
            return [-1, -1]

        last = self.upper_bound(nums, target) - 1

        return [first, last]