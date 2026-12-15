class Solution {
public:
    int countWays(string &s1, string &s2) {
        const int MOD = 1000000007;
        int m = s2.size();

        vector<int> dp(m + 1, 0);
        dp[0] = 1;

        for (char c : s1) {
            for (int j = m; j >= 1; j--) {
                if (c == s2[j - 1]) {
                    dp[j] = (dp[j] + dp[j - 1]) % MOD;
                }
            }
        }

        return dp[m];
    }
};