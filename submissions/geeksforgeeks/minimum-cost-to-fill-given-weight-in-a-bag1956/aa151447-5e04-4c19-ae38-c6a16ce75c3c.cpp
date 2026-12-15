class Solution {
public:
    int minimumCost(vector<int>& cost, int w) {
        const int INF = 1e9;
        vector<int> dp(w + 1, INF);
        dp[0] = 0;

        for (int weight = 1; weight <= (int)cost.size() && weight <= w; weight++) {
            if (cost[weight - 1] == -1)
                continue;

            for (int j = weight; j <= w; j++) {
                if (dp[j - weight] != INF) {
                    dp[j] = min(dp[j], dp[j - weight] + cost[weight - 1]);
                }
            }
        }

        return dp[w] == INF ? -1 : dp[w];
    }
};