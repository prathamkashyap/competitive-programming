class Solution {
public:
    int cntSubsets(vector<int>& arr, int l, int r) {
        const long long MOD = 1000000007;
        int n = arr.size();

        vector<int> freq(n + 1, 0);

        for (int x : arr) {
            if (x <= n)
                freq[x]++;
        }

        vector<long long> power(n + 1, 1);

        for (int i = 1; i <= n; i++)
            power[i] = (power[i - 1] * 2) % MOD;

        vector<int> suffix(n + 2, 0);

        for (int i = n; i >= 0; i--)
            suffix[i] = suffix[i + 1] + freq[i];

        long long required = 1;
        long long ans = 0;

        for (int mex = 0; mex <= r; mex++) {
            if (mex >= l) {
                long long ways = required * power[suffix[mex + 1]] % MOD;
                ans = (ans + ways) % MOD;
            }

            required = required *
                       (power[freq[mex]] - 1 + MOD) % MOD;
        }

        return ans;
    }
};