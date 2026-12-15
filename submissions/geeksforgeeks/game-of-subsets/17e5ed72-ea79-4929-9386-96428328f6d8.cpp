class Solution {
public:
    int countSubsets(vector<int>& arr) {
        const int MOD = 1000000007;

        vector<int> primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        vector<int> mask(31, -1);

        for (int x = 2; x <= 30; x++) {
            int temp = x;
            int m = 0;
            bool valid = true;

            for (int i = 0; i < 10; i++) {
                if (temp % primes[i] == 0) {
                    temp /= primes[i];
                    m |= (1 << i);

                    if (temp % primes[i] == 0) {
                        valid = false;
                        break;
                    }
                }
            }

            if (valid && temp == 1)
                mask[x] = m;
        }

        vector<long long> dp(1 << 10, 0);
        dp[0] = 1;

        for (int x : arr) {
            if (x == 1) {
                for (int m = 0; m < (1 << 10); m++)
                    dp[m] = (dp[m] * 2) % MOD;

                continue;
            }

            if (mask[x] == -1)
                continue;

            vector<long long> next = dp;
            int curMask = mask[x];

            for (int m = 0; m < (1 << 10); m++) {
                if ((m & curMask) == 0) {
                    next[m | curMask] =
                        (next[m | curMask] + dp[m]) % MOD;
                }
            }

            dp = next;
        }

        long long ans = 0;

        for (int m = 1; m < (1 << 10); m++)
            ans = (ans + dp[m]) % MOD;

        return (int)ans;
    }
};