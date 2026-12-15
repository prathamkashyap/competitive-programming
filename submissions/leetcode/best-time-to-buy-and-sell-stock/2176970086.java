/*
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
*/

class Solution {
    public int maxProfit(int[] prices) {
        int minPrice = prices[0];
        int maxProfit = 0;

        for (int i = 1; i < prices.length; i++) {
            maxProfit = Math.max(maxProfit, prices[i] - minPrice);
            minPrice = Math.min(minPrice, prices[i]);
        }

        return maxProfit;
    }
}