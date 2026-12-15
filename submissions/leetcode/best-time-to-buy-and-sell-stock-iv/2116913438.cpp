class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        if (prices.empty() || k == 0)
            return 0;

        vector<int> buy(k + 1, INT_MIN);
        vector<int> sell(k+1, 0);

        for (int price : prices) {
            for (int transaction = 1; transaction <= k; transaction++) {
                buy[transaction] = max(
                    buy[transaction],
                    sell[transaction - 1] - price
                );

                sell[transaction] = max(
                    sell[transaction],
                    buy[transaction] + price
                );
            }
        }

        return sell[k];
    }
};

/*
-------------------------------------------------------
Problem 188. Best Time to Buy and Sell Stock IV

Approach : Dynamic Programming (State Optimized)
Pattern  : Stock DP / State Machine

Time      : O(n * k)
Aux Space : O(k)

Key Insight:
For each transaction, maintain two states:

    buy[i]  = maximum profit after buying for
              transaction i

    sell[i] = maximum profit after selling
              transaction i

For every price, update all transaction states:

    buy[i]  = max(buy[i], sell[i - 1] - price)
    sell[i] = max(sell[i], buy[i] + price)

The first transaction has no previous profit, so:

    buy[1] = max(buy[1], -price)

Only the current states are needed, so we use
O(k) space instead of an O(n * k) DP table.

-------------------------------------------------------
*/