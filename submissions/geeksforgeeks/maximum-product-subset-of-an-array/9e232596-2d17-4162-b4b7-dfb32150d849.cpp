class Solution {
public:
    int findMaxProduct(vector<int>& arr) {
        const long long MOD = 1000000007LL;

        int negCount = 0, zeroCount = 0, nonZeroCount = 0;
        int maxNeg = INT_MIN;

        for (int x : arr) {
            if (x == 0) {
                zeroCount++;
            } else {
                nonZeroCount++;

                if (x < 0) {
                    negCount++;
                    maxNeg = max(maxNeg, x);
                }
            }
        }

        if (nonZeroCount == 0)
            return 0;

        if (nonZeroCount == 1 && negCount == 1) {
            return zeroCount > 0 ? 0 : maxNeg;
        }

        long long product = 1;
        bool skipped = false;

        for (int x : arr) {
            if (x == 0)
                continue;

            if (negCount % 2 == 1 && x == maxNeg && !skipped) {
                skipped = true;
                continue;
            }

            product = product * ((x % MOD + MOD) % MOD) % MOD;
        }

        return (int)product;
    }
};