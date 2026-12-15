class Solution {
public:
    int numberOfWays(int n, int x) {
        constexpr int MOD = 1'000'000'007;
        std::vector<int> dp(n + 1);
        dp[0] = 1;
        
        for (int base = 1; ; ++base) {
            long long power = 1;
            for (int i = 0; i < x; ++i) {
                power *= base;
                if (power > n) break;
            }
            if (power > n) break;
            for (int sum = n; sum >= power; --sum) {
                dp[sum] = (dp[sum] + dp[sum - (int)power]) % MOD;
            }
        }
        return dp[n];
    }
};
