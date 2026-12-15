class Solution {
public:
    int maxDotProduct(vector<int>& a, vector<int>& b) {
        int n = a.size();
        int m = b.size();

        const long long NEG = LLONG_MIN / 4;
        vector<long long> dp(m + 1, NEG);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            for (int j = min(m, i + 1); j >= 1; j--) {
                dp[j] = max(dp[j],
                            dp[j - 1] + 1LL * a[i] * b[j - 1]);
            }
        }

        return (int)dp[m];
    }
};