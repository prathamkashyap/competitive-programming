/*
-------------------------------------------------------
Problem 790. Domino and Tromino Tiling

Approach : Dynamic Programming
Pattern  : 1D DP, Counting

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Let dp[i] be the number of ways to completely tile a
2 x i board.

The recurrence is:

    dp[i] = 2 * dp[i - 1] + dp[i - 3]

Base cases:

    dp[0] = 1
    dp[1] = 1
    dp[2] = 2

Return dp[n] modulo 1e9 + 7.

-------------------------------------------------------
*/

class Solution {
public:
    int numTilings(int n) {
        const long long MOD = 1e9 + 7;

        if (n == 1)
            return 1;

        if (n == 2)
            return 2;

        vector<long long> dp(n + 1);

        dp[0] = 1;
        dp[1] = 1;
        dp[2] = 2;

        for (int i = 3; i <= n; i++) {
            dp[i] = (2 * dp[i - 1] + dp[i - 3]) % MOD;
        }

        return dp[n];
    }
};