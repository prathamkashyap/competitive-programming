class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int maxSum = nums[0];
        int currentSum = nums[0];
        for (int i = 1; i < nums.size(); ++i) {
            currentSum = max(currentSum, 0) + nums[i];
            maxSum = max(maxSum, currentSum);
        }
        return maxSum;
    }
};

/*
-------------------------------------------------------
Problem 53. Maximum Subarray

Approach : Kadane's Algorithm
Pattern  : Dynamic Programming, Greedy

Time      : O(n)
Aux Space : O(1)

Key Insight:
At every position, decide whether it is better to extend
the previous subarray or start a new subarray from the
current element. A negative running sum is never useful
for the next element, so it can be discarded.

-------------------------------------------------------
*/