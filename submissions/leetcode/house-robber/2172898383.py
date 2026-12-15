"""
-------------------------------------------------------
Problem 198. House Robber

Approach : Dynamic Programming
Pattern  : 1D DP, Space Optimization

Time      : O(n)
Aux Space : O(1)

Key Insight:
At each house, choose between robbing it or skipping it.

Rob:  nums[i] + dp[i-2]
Skip: dp[i-1]

Maintain only the previous two DP states.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def rob(self, nums: List[int]) -> int:
        prev2 = 0
        prev1 = 0

        for money in nums:
            curr = max(prev1, prev2 + money)
            prev2 = prev1
            prev1 = curr

        return prev1