"""
-------------------------------------------------------
Problem 416. Partition Equal Subset Sum

Approach : Dynamic Programming
Pattern  : 0/1 Knapsack, Subset Sum

Time      : O(n * target)
Aux Space : O(target)

Key Insight:
The total sum must be even.

Find whether a subset has sum total / 2.
Iterate sums backward to use each number only once.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def canPartition(self, nums: List[int]) -> bool:
        total = sum(nums)

        if total % 2 != 0:
            return False

        target = total // 2
        dp = [False] * (target + 1)
        dp[0] = True

        for x in nums:
            for s in range(target, x - 1, -1):
                dp[s] = dp[s] or dp[s - x]

            if dp[target]:
                return True

        return dp[target]