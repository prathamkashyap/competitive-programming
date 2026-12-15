/*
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
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;

        for (int a = 1; a <= amount; a++) {
            for (int coin : coins) {
                if (coin <= a) {
                    dp[a] = min(dp[a], 1 + dp[a - coin]);
                }
            }
        }

        return dp[amount] > amount ? -1 : dp[amount];
    }
};