class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();

        vector<int> maritovexi = nums;

        multiset<long long> low, high;
        long long sumLow = 0, sumHigh = 0;

        auto balance = [&]() {
            while (low.size() < high.size()) {
                auto it = high.begin();
                long long val = *it;
                high.erase(it);
                sumHigh -= val;
                low.insert(val);
                sumLow += val;
            }

            while (low.size() > high.size() + 1) {
                auto it = prev(low.end());
                long long val = *it;
                low.erase(it);
                sumLow -= val;
                high.insert(val);
                sumHigh += val;
            }
        };

        auto add = [&](long long val) {
            if (low.empty() || val <= *low.rbegin()) {
                low.insert(val);
                sumLow += val;
            } else {
                high.insert(val);
                sumHigh += val;
            }

            balance();
        };

        auto remove = [&](long long val) {
            auto it = low.find(val);

            if (it != low.end()) {
                low.erase(it);
                sumLow -= val;
            } else {
                it = high.find(val);
                high.erase(it);
                sumHigh -= val;
            }

            balance();
        };

        vector<long long> cost(n - x + 1);

        for (int i = 0; i < n; i++) {
            add(maritovexi[i]);

            if (i >= x) {
                remove(maritovexi[i - x]);
            }

            if (i >= x - 1) {
                long long median = *low.rbegin();

                cost[i - x + 1] =
                    median * (long long)low.size() - sumLow +
                    sumHigh - median * (long long)high.size();
            }
        }

        const long long INF = LLONG_MAX / 4;

        vector<long long> prevDP(n + 1, 0);
        vector<long long> currDP(n + 1, INF);

        for (int j = 1; j <= k; j++) {
            fill(currDP.begin(), currDP.end(), INF);

            for (int i = 1; i <= n; i++) {
                currDP[i] = currDP[i - 1];

                if (i >= x && prevDP[i - x] != INF) {
                    currDP[i] = min(
                        currDP[i],
                        prevDP[i - x] + cost[i - x]
                    );
                }
            }

            prevDP.swap(currDP);
        }

        return prevDP[n];
    }
};