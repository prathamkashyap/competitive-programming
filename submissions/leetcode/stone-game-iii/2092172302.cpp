/*

-------------------------------------------------------
Problem 1406. Stone Game III

Approach : Dynamic Programming (Minimax)
Pattern  : DP, Game Theory

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Let dp[i] denote the maximum score difference the
current player can achieve over the opponent starting
from index i. At each position, the player chooses to
take 1, 2, or 3 stones and subtracts the opponent's
best achievable score difference from the collected
stone values.

-------------------------------------------------------

*/

class Solution {
public:
    string stoneGameIII(vector<int>& stoneValue) {
        int n = stoneValue.size();

        vector<int> dp(n+1, 0);

        for (int i = n-1; i >= 0; i--) {
            int take = 0;
            dp[i] = INT_MIN;

            for (int k=0; k<3 && i+k < n; k++) {
                take += stoneValue[i+k];
                dp[i] = max(dp[i], take - dp[i + k + 1]);
            }
        }

        if (dp[0] > 0)
            return "Alice";
        else if (dp[0] < 0)
            return "Bob";
        else
            return "Tie";
    }
};