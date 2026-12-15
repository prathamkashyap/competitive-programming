class Solution {
public:
    int minProd(vector<int>& arr) {
        int neg = 0;
        int zero = 0;
        int product = 1;
        int maxNeg = INT_MIN;
        int minPos = INT_MAX;

        for (int x : arr) {
            if (x == 0) {
                zero++;
                continue;
            }

            product *= x;

            if (x < 0) {
                neg++;
                maxNeg = max(maxNeg, x);
            } else {
                minPos = min(minPos, x);
            }
        }

        if (neg == 0) {
            if (zero > 0)
                return 0;
            return minPos;
        }

        if (neg % 2 == 1)
            return product;

        return product / maxNeg;
    }
};