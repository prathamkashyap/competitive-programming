class Solution {
public:
    int minimumCost(int x, int s, int m, int l, int cs, int cm, int cl) {
        int maxSize = max({s, m, l});
        const int INF = 1e9;

        vector<int> dp(x + maxSize, INF);
        dp[0] = 0;

        for (int area = 0; area < x; area++) {
            if (dp[area] == INF)
                continue;

            dp[area + s] = min(dp[area + s], dp[area] + cs);
            dp[area + m] = min(dp[area + m], dp[area] + cm);
            dp[area + l] = min(dp[area + l], dp[area] + cl);
        }

        int ans = INF;

        for (int area = x; area < x + maxSize; area++)
            ans = min(ans, dp[area]);

        return ans;
    }
};