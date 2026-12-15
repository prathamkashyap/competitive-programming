class Solution {
public:
    int minimumChanges(string s, int k) {
        int n = s.size();
        const int INF = 1e9;

        vector<vector<int>> cost(n + 1, vector<int>(n + 1, INF));

        for (int len = 2; len <= n; len++) {
            for (int d = 1; d < len; d++) {
                if (len % d != 0) {
                    continue;
                }

                for (int i = 0; i + len <= n; i++) {
                    int changes = 0;

                    for (int r = 0; r < d; r++) {
                        int left = i + r;
                        int right = i + len - d + r;

                        while (left < right) {
                            if (s[left] != s[right]) {
                                changes++;
                            }

                            left += d;
                            right -= d;
                        }
                    }

                    cost[i][i + len] = min(cost[i][i + len], changes);
                }
            }
        }

        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;

        for (int parts = 1; parts <= k; parts++) {
            for (int end = 2 * parts; end <= n; end++) {
                for (int start = 2 * (parts - 1); start <= end - 2; start++) {
                    if (dp[parts - 1][start] == INF) {
                        continue;
                    }

                    dp[parts][end] = min(
                        dp[parts][end],
                        dp[parts - 1][start] + cost[start][end]
                    );
                }
            }
        }

        return dp[k][n];
    }
};
