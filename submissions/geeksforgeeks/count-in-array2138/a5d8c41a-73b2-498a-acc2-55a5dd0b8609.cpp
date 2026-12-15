class Solution {
public:
    int count(int n, int m) {
        const int MOD = 1000000007;

        vector<int> dp(m + 1, 1);

        for (int len = 2; len <= n; len++) {
            vector<int> next(m + 1, 0);

            for (int x = 1; x <= m; x++) {
                for (int y = 1; y <= m; y++) {
                    if (x % y == 0 || y % x == 0) {
                        next[x] = (next[x] + dp[y]) % MOD;
                    }
                }
            }

            dp = next;
        }

        long long ans = 0;

        for (int x = 1; x <= m; x++)
            ans = (ans + dp[x]) % MOD;

        return (int)ans;
    }
};