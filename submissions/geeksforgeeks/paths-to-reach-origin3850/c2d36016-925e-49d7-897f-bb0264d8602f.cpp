class Solution {
public:
    int ways(int x, int y) {
        const int MOD = 1000000007;

        vector<long long> dp(y + 1, 1);

        for (int i = 1; i <= x; i++) {
            for (int j = 1; j <= y; j++) {
                dp[j] = (dp[j] + dp[j - 1]) % MOD;
            }
        }

        return dp[y];
    }
};