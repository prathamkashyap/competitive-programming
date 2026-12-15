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

class Solution {
    public int maxProduct(int[] nums) {
        int currMax = nums[0];
        int currMin = nums[0];
        int ans = nums[0];

        for (int i = 1; i < nums.length; i++) {
            int x = nums[i];

            if (x < 0) {
                int temp = currMax;
                currMax = currMin;
                currMin = temp;
            }

            currMax = Math.max(x, currMax * x);
            currMin = Math.min(x, currMin * x);

            ans = Math.max(ans, currMax);
        }

        return ans;
    }
}