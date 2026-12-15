class Solution {
public:
    int maxAmount(vector<int>& arr, int k) {
        const long long MOD = 1000000007;

        sort(arr.begin(), arr.end(), greater<int>());

        long long remaining = k;
        long long ans = 0;
        int active = 0;
        int prev = 0;

        for (int i = 0; i < (int)arr.size() && remaining > 0; ) {
            int cur = arr[i];

            while (i < (int)arr.size() && arr[i] == cur) {
                active++;
                i++;
            }

            if (prev == 0)
                prev = cur;

            int next = (i < (int)arr.size()) ? arr[i] : 0;

            long long levels = prev - next;
            long long tickets = levels * active;

            if (tickets <= remaining) {
                long long sum = (long long)(prev + next + 1) * levels / 2;

                ans = (ans + (sum % MOD) * active) % MOD;
                remaining -= tickets;
            } else {
                long long fullLevels = remaining / active;
                long long extra = remaining % active;

                long long sum = (long long)(prev + (prev - fullLevels + 1))
                              * fullLevels / 2;

                ans = (ans + sum % MOD * active) % MOD;

                int nextPrice = prev - fullLevels;
                ans = (ans + extra * nextPrice) % MOD;

                remaining = 0;
                break;
            }

            prev = next;
        }

        return (int)ans;
    }
};