class Solution {
public:
    static const long long MOD = 1000000007;

    long long modPow(long long base, long long exp) {
        long long res = 1;

        while (exp > 0) {
            if (exp & 1)
                res = res * base % MOD;

            base = base * base % MOD;
            exp >>= 1;
        }

        return res;
    }

    int computeValue(int n) {
        long long fact2n = 1, factn = 1;

        for (int i = 1; i <= 2 * n; i++) {
            fact2n = fact2n * i % MOD;

            if (i == n)
                factn = fact2n;
        }

        long long invFactn = modPow(factn, MOD - 2);

        return fact2n * invFactn % MOD * invFactn % MOD;
    }
};