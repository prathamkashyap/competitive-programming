"""
-------------------------------------------------------
Problem 2333. Minimum Sum of Squared Difference

Approach : Greedy + Binary Search on Answer
Pattern  : Array, Greedy, Binary Search

Time      : O(n log D)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Combine both operation budgets:

    K = k1 + k2

Binary-search the minimum achievable maximum difference
D. For a candidate limit x, the required operations are:

    sum(max(0, diff[i] - x))

After finding the minimum feasible limit:
- Reduce every difference greater than the limit.
- Spend remaining operations reducing differences
  equal to the limit by one.
- Calculate the sum of squares.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def minSumSquareDiff(
        self,
        nums1: List[int],
        nums2: List[int],
        k1: int,
        k2: int
    ) -> int:
        diff = [abs(a - b) for a, b in zip(nums1, nums2)]
        k = k1 + k2

        if sum(diff) <= k:
            return 0

        left = 0
        right = max(diff)

        while left < right:
            mid = left + (right - left) // 2
            needed = 0

            for d in diff:
                needed += max(0, d - mid)

                if needed > k:
                    break

            if needed <= k:
                right = mid
            else:
                left = mid + 1

        remaining = k

        for i in range(len(diff)):
            if diff[i] > left:
                remaining -= diff[i] - left
                diff[i] = left

        for i in range(len(diff)):
            if remaining == 0:
                break

            if diff[i] == left:
                diff[i] -= 1
                remaining -= 1

        return sum(d * d for d in diff)