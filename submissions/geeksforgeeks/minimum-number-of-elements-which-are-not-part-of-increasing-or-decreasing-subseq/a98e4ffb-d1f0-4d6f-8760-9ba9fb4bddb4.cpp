class Solution {
public:
    int minCount(vector<int>& arr) {
        const int INF = -1000000;
        vector<vector<int>> dp(102, vector<int>(102, INF));
        dp[0][101] = 0;

        for (int x : arr) {
            vector<vector<int>> next = dp;

            for (int inc = 0; inc <= 101; inc++) {
                for (int dec = 0; dec <= 101; dec++) {
                    if (dp[inc][dec] == INF)
                        continue;

                    if (x > inc)
                        next[x][dec] = max(next[x][dec], dp[inc][dec] + 1);

                    if (x < dec)
                        next[inc][x] = max(next[inc][x], dp[inc][dec] + 1);
                }
            }

            dp.swap(next);
        }

        int best = 0;

        for (int inc = 0; inc <= 101; inc++) {
            for (int dec = 0; dec <= 101; dec++)
                best = max(best, dp[inc][dec]);
        }

        return arr.size() - best;
    }
};