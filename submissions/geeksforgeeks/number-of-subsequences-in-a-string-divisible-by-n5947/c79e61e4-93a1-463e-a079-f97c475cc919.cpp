class Solution {
public:
    int countSubsequences(string &s, int n) {
        const int MOD = 1000000007;
        vector<long long> dp(n, 0);

        for (char ch : s) {
            int d = ch - '0';
            vector<long long> next = dp;

            next[d % n]++;

            for (int r = 0; r < n; r++) {
                int nr = (r * 10LL + d) % n;
                next[nr] = (next[nr] + dp[r]) % MOD;
            }

            dp.swap(next);
        }

        return dp[0] % MOD;
    }
};