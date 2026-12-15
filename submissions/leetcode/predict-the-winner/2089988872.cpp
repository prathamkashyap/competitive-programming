/*

-------------------------------------------------------
Problem 486. Predict the Winner

Approach : Dynamic Programming (Minimax)
Pattern  : DP, Game Theory

Time      : O(n²)
Aux Space : O(n²)
Output    : O(1)

Key Insight:
Let dp[i][j] denote the maximum score difference the
current player can achieve over the opponent when
playing optimally on the subarray nums[i...j].

If the current player picks the left element:
    nums[i] - dp[i+1][j]

If the current player picks the right element:
    nums[j] - dp[i][j-1]

Choose the better option.

-------------------------------------------------------

*/

class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int n = nums.size();

        vector<vector<int>> dp(n, vector<int>(n));

        for (int i=0; i<n; i++) {
            dp[i][i] = nums[i];
        }

        for (int len=2; len <= n; len++) {
            for (int i=0; i+len-1 < n; i++) {
                int j = i + len - 1;

                dp[i][j] = max(
                    nums[i] - dp[i+1][j],
                    nums[j] - dp[i][j-1]
                );
            }
        }

        return dp[0][n-1] >= 0;
    }
};