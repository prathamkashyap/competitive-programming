"""
-------------------------------------------------------
Problem 2778. Sum of Squares of Special Elements

Approach : Enumeration
Pattern  : Array, Math

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
An element is special if its 1-based index divides n.

If n % (i + 1) == 0, add nums[i] * nums[i] to the sum.

-------------------------------------------------------
"""

class Solution:
    def sumOfSquares(self, nums: list[int]) -> int:
        n = len(nums)
        ans = 0

        for i in range(n):
            if n % (i + 1) == 0:
                ans += nums[i] * nums[i]

        return ans