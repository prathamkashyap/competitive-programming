
class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1000000007;

        long long even = 1;
        long long odd = 0;
        long long ans = 0;

        int prefixSum = 0;

        for (int num : arr) {
            prefixSum = (prefixSum + num) % 2;

            if (prefixSum == 0) {
                ans = (ans + odd) % MOD;
                even++;
            } else {
                ans = (ans + even) % MOD;
                odd++;
            }
        }

        return static_cast<int>(ans);
    }
};
