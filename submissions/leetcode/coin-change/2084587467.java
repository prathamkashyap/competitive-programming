/*

-------------------------------------------------------
Problem 322. Coin Change

Approach : Dynamic Programming (Bottom-Up)
Pattern  : DP, Unbounded Knapsack

Time      : O(n × amount)
Aux Space : O(amount)
Output    : O(1)

Key Insight:
Let dp[i] denote the minimum number of coins required to
make amount i. For each amount, try every coin and update
the answer using:

    dp[i] = min(dp[i], dp[i - coin] + 1)

Since each coin can be used unlimited times, every state
considers all coin denominations.

-------------------------------------------------------

*/

class Solution {
    public int coinChange(int[] coins, int amount) {
        int[] dp = new int[amount + 1];
        Arrays.fill(dp, amount + 1);
        dp[0] = 0;
        
        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                if (coin <= i) {
                    dp[i] = Math.min(dp[i], dp[i - coin] + 1);
                }
            }
        }
        
        return dp[amount] > amount ? -1 : dp[amount];
    }
}