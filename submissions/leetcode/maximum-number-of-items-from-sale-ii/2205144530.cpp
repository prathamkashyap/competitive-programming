class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int minPrice = INT_MAX;

        vector<int> freq(n + 1, 0), gain(n + 1, 0);

        for (const auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        for (int f = 1; f <= n; f++) {
            if (freq[f] == 0) continue;

            for (int j = f; j <= n; j += f) {
                gain[f] += freq[j];
            }

            gain[f]--;
        }

        vector<pair<int, int>> offers;

        for (const auto& item : items) {
            int f = item[0], p = item[1];

            if (gain[f] > 0 && p < 2LL * minPrice) {
                offers.push_back({p, gain[f]});
            }
        }

        sort(offers.begin(), offers.end());

        long long remaining = budget;
        long long ans = 0;

        for (auto [price, count] : offers) {
            long long buy = min(remaining / price, (long long)count);

            ans += 2 * buy;
            remaining -= buy * price;

            if (remaining < minPrice) break;
        }

        ans += remaining / minPrice;

        return ans;
    }
};