/*
-------------------------------------------------------
Problem 70. Climbing Stairs

Approach : Dynamic Programming + Space Optimization
Pattern  : 1D DP, Fibonacci

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
To reach step i, the last move must come from either
step i - 1 or step i - 2.

    dp[i] = dp[i - 1] + dp[i - 2]

Only the previous two states are needed, so maintain
two variables instead of a DP array.

-------------------------------------------------------
*/

class Solution {
public:
    int climbStairs(int n) {
        int prev2 = 1;
        int prev1 = 1;

        for (int i = 2; i <= n; i++) {
            int current = prev1 + prev2;

            prev2 = prev1;
            prev1 = current;
        }

        return prev1;
    }
};