class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int cheapest = INT_MAX;

        for (const auto& item : items) {
            cheapest = min(cheapest, item[1]);
        }

        vector<int> dp(budget + 1);

        for (int i = 0; i <= budget; i++) {
            dp[i] = i / cheapest;
        }

        for (const auto& item : items) {
            int factor = item[0];
            int price = item[1];
            int gain = 0;

            for (const auto& other : items) {
                if (other[0] % factor == 0) {
                    gain++;
                }
            }

            for (int j = budget; j >= price; j--) {
                dp[j] = max(dp[j], dp[j - price] + gain);
            }
        }

        return dp[budget];
    }
};