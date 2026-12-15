class Solution {
public:
    int minCost(int n, int i, int d, int c) {
        vector<long long> dp(2 * n + 2, LLONG_MAX);

        dp[0] = 0;

        for (int x = 1; x <= 2 * n; x++) {
            dp[x] = dp[x - 1] + i;

            if (x % 2 == 0) {
                dp[x] = min(dp[x], dp[x / 2] + c);
            } else {
                dp[x] = min(dp[x], dp[x / 2] + c + i);
                dp[x] = min(dp[x], dp[(x + 1) / 2] + c + d);
            }
        }

        return (int)dp[n];
    }
};