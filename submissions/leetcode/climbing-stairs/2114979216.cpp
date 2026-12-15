class Solution {
public:
    int climbStairs(int n) {
        if (n == 0 || n == 1) {
            return 1;
        }
        int prev = 1, curr = 1;
        for (int i = 2; i <= n; i++) {
            int temp = curr;
            curr = prev + curr;
            prev = temp;
        }
        return curr;
    }
};

/*
-------------------------------------------------------
Problem 70. Climbing Stairs

Approach : Dynamic Programming (Space Optimized)
Pattern  : Fibonacci / 1D DP

Time      : O(n)
Aux Space : O(1)

Key Insight:
To reach step `i`, the last move can either be:

1. A 1-step move from step `i - 1`
2. A 2-step move from step `i - 2`

Therefore:

    dp[i] = dp[i - 1] + dp[i - 2]

Only the previous two states are required, so the
DP array can be compressed into two variables.

Base Cases:
    dp[0] = 1
    dp[1] = 1

-------------------------------------------------------
*/