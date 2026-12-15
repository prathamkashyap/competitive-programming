class Solution {
public:
    long long findKthSmallest(vector<int>& coins, int k) {
        int n = coins.size();
        int totalMasks = 1 << n;

        vector<long long> lcm(totalMasks, 1);

        // Precompute LCM for every subset.
        for (int mask = 1; mask < totalMasks; mask++) {
            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    long long a = lcm[mask ^ (1 << i)];
                    long long b = coins[i];

                    lcm[mask] = a / gcd(a, b) * b;
                    break;
                }
            }
        }

        auto countAmounts = [&](long long x) {
            long long count = 0;

            for (int mask = 1; mask < totalMasks; mask++) {
                long long multiples = x / lcm[mask];

                if (__builtin_popcount(mask) % 2 == 1)
                    count += multiples;
                else
                    count -= multiples;
            }

            return count;
        };

        long long low = 1;
        long long high = 1LL * (*min_element(coins.begin(), coins.end())) * k;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            if (countAmounts(mid) >= k)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};