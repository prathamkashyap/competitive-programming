#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maximumTripletValue(vector<int>& nums) {
        long long max_value = 0;
        long long max_i = 0, max_diff = 0;
        int n = nums.size();

        for (int j = 1; j < n - 1; j++) {
            max_i = max(max_i, (long long)nums[j - 1]);
            max_diff = max(max_diff, max_i - nums[j]);
            max_value = max(max_value, max_diff * nums[j + 1]);
        }
        return max_value;
    }
};
