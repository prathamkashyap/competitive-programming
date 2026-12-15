/*
-------------------------------------------------------
Problem 152. Maximum Product Subarray

Approach : Dynamic Programming
Pattern  : Kadane's Algorithm, Arrays

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track both the maximum and minimum products ending
at the current index.

A negative number can turn the minimum product into
the maximum product, so both values are necessary.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int currMax = nums[0];
        int currMin = nums[0];
        int ans = nums[0];

        for (int i = 1; i < nums.size(); i++) {
            int x = nums[i];

            if (x < 0) {
                swap(currMax, currMin);
            }

            currMax = max(x, currMax * x);
            currMin = min(x, currMin * x);

            ans = max(ans, currMax);
        }

        return ans;
    }
};