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

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = prices[0];
        int maxProfit = 0;

        for (int i = 1; i < prices.size(); i++) {
            maxProfit = max(maxProfit, prices[i] - minPrice);
            minPrice = min(minPrice, prices[i]);
        }

        return maxProfit;
    }
};