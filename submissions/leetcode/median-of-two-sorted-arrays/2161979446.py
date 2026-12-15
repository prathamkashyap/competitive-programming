"""
-------------------------------------------------------
Problem 4. Median of Two Sorted Arrays

Approach : Binary Search on Partition
Pattern  : Binary Search, Divide and Conquer

Time      : O(log(min(m, n)))
Aux Space : O(1)
Output    : O(1)

Key Insight:
Binary-search the partition of the smaller array.

Let:

    left1 | right1
    left2 | right2

A valid partition satisfies:

    left1 <= right2
    left2 <= right1

Then:
- Odd total length  -> max(left1, left2)
- Even total length -> (max(left1, left2) +
                         min(right1, right2)) / 2

-------------------------------------------------------
"""

class Solution:
    def findMedianSortedArrays(self, nums1: list[int], nums2: list[int]) -> float:
        if len(nums1) > len(nums2):
            nums1, nums2 = nums2, nums1

        m = len(nums1)
        n = len(nums2)

        left = 0
        right = m

        half = (m + n + 1) // 2

        while left <= right:
            partition1 = (left + right) // 2
            partition2 = half - partition1

            left1 = float("-inf") if partition1 == 0 else nums1[partition1 - 1]
            right1 = float("inf") if partition1 == m else nums1[partition1]

            left2 = float("-inf") if partition2 == 0 else nums2[partition2 - 1]
            right2 = float("inf") if partition2 == n else nums2[partition2]

            if left1 <= right2 and left2 <= right1:
                if (m + n) % 2 == 1:
                    return float(max(left1, left2))

                return (max(left1, left2) + min(right1, right2)) / 2.0

            if left1 > right2:
                right = partition1 - 1
            else:
                left = partition1 + 1

        return 0.0