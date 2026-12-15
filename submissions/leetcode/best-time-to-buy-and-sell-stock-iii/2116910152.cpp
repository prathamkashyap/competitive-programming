class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int buy1 = INT_MIN;
        int sell1 = 0;

        int buy2 = INT_MIN;
        int sell2 = 0;

        for (int price : prices) {
            buy1 = max(buy1, -price);
            sell1 = max(sell1, buy1 + price);

            buy2 = max(buy2, sell1 - price);
            sell2 = max(sell2, buy2 + price);
        }
        
        return sell2;
    }
};

/*
-------------------------------------------------------
Problem 123. Best Time to Buy and Sell Stock III

Approach : Dynamic Programming (State Optimized)
Pattern  : Stock DP / State Machine

Time      : O(n)
Aux Space : O(1)

Key Insight:
We can make at most 2 transactions.

Maintain four states:

    buy1  = maximum profit after buying for transaction 1
    sell1 = maximum profit after selling transaction 1

    buy2  = maximum profit after buying for transaction 2
    sell2 = maximum profit after selling transaction 2

For every price:

    buy1  = max(buy1, -price)
    sell1 = max(sell1, buy1 + price)

    buy2  = max(buy2, sell1 - price)
    sell2 = max(sell2, buy2 + price)

The answer is the maximum profit after completing
at most two transactions: sell2.

-------------------------------------------------------
*/