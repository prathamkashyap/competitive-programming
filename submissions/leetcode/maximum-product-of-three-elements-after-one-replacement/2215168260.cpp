#include <cstdlib>
#include <vector>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long mx1 = 0;
        long long mx2 = 0;

        for (int num : nums) {
            long long val = llabs(static_cast<long long>(num));
            if (val > mx1) {
                mx2 = mx1;
                mx1 = val;
            } else if (val > mx2) {
                mx2 = val;
            }
        }
        return 100000LL * mx1 * mx2;
    }
};