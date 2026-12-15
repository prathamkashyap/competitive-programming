"""
-------------------------------------------------------
Problem 121. Best Time to Buy and Sell Stock

Approach : Greedy
Pattern  : Arrays, One-Pass Optimization

Time      : O(n)
Aux Space : O(1)

Key Insight:
Buy at the minimum price seen so far.
Sell at the current price to maximize profit.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        min_price = prices[0]
        max_profit = 0

        for price in prices[1:]:
            max_profit = max(max_profit, price - min_price)
            min_price = min(min_price, price)

        return max_profit