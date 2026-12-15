class Solution {
public:
    int maxSubsetXOR(vector<int>& arr) {
        int basis[21] = {};

        for (int x : arr) {
            for (int bit = 20; bit >= 0; bit--) {
                if (!(x & (1 << bit)))
                    continue;

                if (basis[bit])
                    x ^= basis[bit];
                else {
                    basis[bit] = x;
                    break;
                }
            }
        }

        int ans = 0;

        for (int bit = 20; bit >= 0; bit--) {
            ans = max(ans, ans ^ basis[bit]);
        }

        return ans;
    }
};