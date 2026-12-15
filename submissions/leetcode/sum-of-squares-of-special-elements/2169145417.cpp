/*
-------------------------------------------------------
Problem 2778. Sum of Squares of Special Elements

Approach : Enumeration
Pattern  : Array, Math

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
An element is special if its 1-based index divides n.

If n % (i + 1) == 0, add nums[i] * nums[i] to the sum.

-------------------------------------------------------
*/

class Solution {
public:
    int sumOfSquares(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (n % (i + 1) == 0)
                ans += nums[i] * nums[i];
        }

        return ans;
    }
};