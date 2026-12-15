/*
## Complexity Analysis

**Time Complexity:** `O(n)`
- The array is traversed once.
- Each day's price is processed exactly once.

**Space Complexity:** `O(1)`
- Only a single variable (`profit`) is used.
*/

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int profit = 0;

        for (int i = 1; i < prices.size(); i++) {
            if (prices[i] > prices[i - 1])
                profit += prices[i] - prices[i - 1];
        }

        return profit;
    }
};