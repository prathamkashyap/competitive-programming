/*
-------------------------------------------------------
Problem 279. Perfect Squares

Approach : Dynamic Programming
Pattern  : Unbounded Knapsack

Time      : O(n * sqrt(n))
Aux Space : O(n)
Output    : Minimum number of perfect squares

Key Insight:
For every number i, try all perfect squares j*j <= i.

dp[i] = min(dp[i], 1 + dp[i - j*j])

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int numSquares(int n) {
        vector<int> dp(n + 1, n + 1);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j * j <= i; j++) {
                dp[i] = min(dp[i], 1 + dp[i - j * j]);
            }
        }

        return dp[n];
    }
};