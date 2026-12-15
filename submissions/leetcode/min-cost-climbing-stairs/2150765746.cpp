/*
-------------------------------------------------------
Problem 746. Min Cost Climbing Stairs

Approach : Dynamic Programming + Space Optimization
Pattern  : 1D DP, Rolling Variables

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
To reach step i, we can come from either step i - 1
or step i - 2.

    dp[i] = cost[i] + min(dp[i - 1], dp[i - 2])

Only the previous two DP values are required, so we
store them using two variables.

At the end, we can reach the top from either of the
last two steps, so return their minimum cost.

-------------------------------------------------------
*/

class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int prev2 = cost[0];
        int prev1 = cost[1];

        for (int i = 2; i < cost.size(); i++) {
            int current = cost[i] + min(prev1, prev2);

            prev2 = prev1;
            prev1 = current;
        }

        return min(prev1, prev2);
    }
};