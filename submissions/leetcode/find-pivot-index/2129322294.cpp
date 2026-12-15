/*
-------------------------------------------------------
Problem 724. Find Pivot Index

Approach : Prefix Sum
Pattern  : Array / Prefix Sum

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Compute the total sum first. While scanning the array,
maintain the sum of elements strictly to the left.

For index i:

    rightSum = totalSum - leftSum - nums[i]

If leftSum equals rightSum, i is the pivot index.

-------------------------------------------------------
*/

class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int totalSum = 0;

        for (int num : nums)
            totalSum += num;

        int leftSum = 0;

        for (int i = 0; i < nums.size(); i++) {
            int rightSum = totalSum - leftSum - nums[i];

            if (leftSum == rightSum)
                return i;

            leftSum += nums[i];
        }

        return -1;
    }
};