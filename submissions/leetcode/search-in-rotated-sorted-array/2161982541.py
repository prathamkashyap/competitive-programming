"""
-------------------------------------------------------
Problem 33. Search in Rotated Sorted Array

Approach : Binary Search
Pattern  : Binary Search, Rotated Array

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
At every step, at least one half of the rotated array
is sorted.

If the left half is sorted:
    - If target lies inside it, search left.
    - Otherwise, search right.

Otherwise, the right half is sorted:
    - If target lies inside it, search right.
    - Otherwise, search left.

-------------------------------------------------------
"""

class Solution:
    def search(self, nums: list[int], target: int) -> int:
        left = 0
        right = len(nums) - 1

        while left <= right:
            mid = left + (right - left) // 2

            if nums[mid] == target:
                return mid

            if nums[left] <= nums[mid]:
                if nums[left] <= target < nums[mid]:
                    right = mid - 1
                else:
                    left = mid + 1
            else:
                if nums[mid] < target <= nums[right]:
                    left = mid + 1
                else:
                    right = mid - 1

        return -1