#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maximumTripletValue(vector<int>& nums) {
        long long maxVal = 0;
        int n = nums.size();
        int maxSuffix = 0;   
        vector<int> maxRight(n);

        for (int k = n - 1; k >= 0; k--) {
            maxSuffix = max(maxSuffix, nums[k]);
            maxRight[k] = maxSuffix;
        }

        int maxLeft = nums[0];
        for (int j = 1; j < n - 1; j++) {
            if (maxLeft > nums[j]) {
                long long tripletValue = (long long)(maxLeft - nums[j]) * maxRight[j + 1];
                maxVal = max(maxVal, tripletValue);
            }
            maxLeft = max(maxLeft, nums[j]);
        }

        return maxVal;
    }
};
