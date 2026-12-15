"""
-------------------------------------------------------
Problem 322. Coin Change

Approach : Dynamic Programming
Pattern  : Unbounded Knapsack

Time      : O(amount * n)
Aux Space : O(amount)

Key Insight:
dp[a] stores the minimum coins needed to make amount a.

For each coin <= a:
    dp[a] = min(dp[a], 1 + dp[a - coin])

Coins can be used unlimited times.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def coinChange(self, coins: List[int], amount: int) -> int:
        dp = [amount + 1] * (amount + 1)
        dp[0] = 0

        for a in range(1, amount + 1):
            for coin in coins:
                if coin <= a:
                    dp[a] = min(dp[a], 1 + dp[a - coin])

        return dp[amount] if dp[amount] <= amount else -1