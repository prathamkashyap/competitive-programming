/*
-------------------------------------------------------
Problem 1621. Number of Sets of K Non-Overlapping
Line Segments

Approach : Combinatorics
Pattern  : Dynamic Programming / Combinations

Time      : O(n + k)
Aux Space : O(n)
Output    : O(1)

Key Insight:
A valid set of k non-overlapping segments can be
represented by choosing 2k endpoints from n+k-1
positions.

Therefore, the answer is:

    C(n + k - 1, 2k)

Compute the combination using Pascal's identity.

-------------------------------------------------------
*/

class Solution {
public:
    int numberOfSets(int n, int k) {
        const long long MOD = 1e9 + 7;

        vector<long long> dp(2 * k + 1, 0);
        dp[0] = 1;

        for (int i = 1; i <= n + k - 1; i++) {
            for (int j = min(2 * k, i); j >= 1; j--) {
                dp[j] = (dp[j] + dp[j - 1]) % MOD;
            }
        }

        return dp[2 * k];
    }
};