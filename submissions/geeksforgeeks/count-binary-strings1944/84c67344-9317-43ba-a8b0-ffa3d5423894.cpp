class Solution {
public:
    int countStrings(int n, int k) {
        const int MOD = 1000000007;

        if (k >= n)
            return 0;

        vector<int> dp0(k + 1, 0), dp1(k + 1, 0);
        dp0[0] = 1;

        for (int i = 1; i <= n; i++) {
            vector<int> next0(k + 1, 0), next1(k + 1, 0);

            for (int j = 0; j <= k; j++) {
                next0[j] = ((long long)dp0[j] + dp1[j]) % MOD;

                next1[j] = dp0[j];

                if (j > 0)
                    next1[j] = (next1[j] + (long long)dp1[j - 1]) % MOD;
            }

            dp0 = move(next0);
            dp1 = move(next1);
        }

        return ((long long)dp0[k] + dp1[k]) % MOD;
    }
};