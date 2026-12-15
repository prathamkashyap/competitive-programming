/*
-------------------------------------------------------
Problem 714. Best Time to Buy and Sell Stock with
Transaction Fee

Approach : Dynamic Programming + Space Optimization
Pattern  : Stock DP, State Machine

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain two states:

    cash -> maximum profit when not holding a stock
    hold -> maximum profit when holding a stock

For every price:

    cash = max(cash, hold + price - fee)
    hold = max(hold, oldCash - price)

The transaction fee is paid when selling.

-------------------------------------------------------
*/

class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int cash = 0;
        int hold = -prices[0];

        for (int price : prices) {
            int oldCash = cash;

            cash = max(cash, hold + price - fee);
            hold = max(hold, oldCash - price);
        }

        return cash;
    }
};