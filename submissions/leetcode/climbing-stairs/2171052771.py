"""
-------------------------------------------------------
Problem 70. Climbing Stairs

Approach : Dynamic Programming + Space Optimization
Pattern  : 1D DP, Fibonacci

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
To reach step i, the last move must come from either
step i - 1 or step i - 2.

    dp[i] = dp[i - 1] + dp[i - 2]

Only the previous two states are needed, so maintain
two variables instead of a DP array.

-------------------------------------------------------
"""

class Solution:
    def climbStairs(self, n: int) -> int:
        prev2 = 1
        prev1 = 1

        for i in range(2, n + 1):
            current = prev1 + prev2

            prev2 = prev1
            prev1 = current

        return prev1