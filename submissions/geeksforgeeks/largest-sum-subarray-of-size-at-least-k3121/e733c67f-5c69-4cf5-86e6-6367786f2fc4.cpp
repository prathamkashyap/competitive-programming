class Solution {
public:
    long long maxSumWithK(vector<int>& arr, int k) {
        int n = arr.size();

        vector<long long> prefix(n + 1, 0);

        for (int i = 0; i < n; i++)
            prefix[i + 1] = prefix[i] + arr[i];

        long long ans = LLONG_MIN;
        long long minPrefix = 0;

        for (int i = k; i <= n; i++) {
            minPrefix = min(minPrefix, prefix[i - k]);
            ans = max(ans, prefix[i] - minPrefix);
        }

        return ans;
    }
};