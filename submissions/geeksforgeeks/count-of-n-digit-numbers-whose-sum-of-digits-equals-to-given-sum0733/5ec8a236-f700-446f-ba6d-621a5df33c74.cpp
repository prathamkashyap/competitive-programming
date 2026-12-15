class Solution {
public:
    int countWays(int n, int sum) {
        vector<vector<int>> dp(n + 1, vector<int>(sum + 1, 0));

        // First digit cannot be 0.
        for (int d = 1; d <= 9 && d <= sum; d++)
            dp[1][d] = 1;

        // Remaining digits can be 0 to 9.
        for (int len = 2; len <= n; len++) {
            for (int s = 0; s <= sum; s++) {
                for (int d = 0; d <= 9 && d <= s; d++) {
                    dp[len][s] += dp[len - 1][s - d];
                }
            }
        }

        return dp[n][sum] == 0 ? -1 : dp[n][sum];
    }
};