"""
-------------------------------------------------------
Problem 153. Find Minimum in Rotated Sorted Array

Approach : Binary Search
Pattern  : Binary Search, Rotated Array

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Compare nums[mid] with nums[right].

If nums[mid] > nums[right]:
    The minimum must be to the right of mid.

Otherwise:
    The minimum is at mid or to its left.

Therefore:
    nums[mid] > nums[right] -> left = mid + 1
    otherwise               -> right = mid

When left == right, nums[left] is the minimum.

-------------------------------------------------------
"""

class Solution:
    def findMin(self, nums: list[int]) -> int:
        left = 0
        right = len(nums) - 1

        while left < right:
            mid = left + (right - left) // 2

            if nums[mid] > nums[right]:
                left = mid + 1
            else:
                right = mid

        return nums[left]