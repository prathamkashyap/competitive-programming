/*
-------------------------------------------------------
Problem 643. Maximum Average Subarray I

Approach : Sliding Window
Pattern  : Fixed-Size Window

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Since every candidate subarray has exactly `k` elements,
the one with the maximum average is also the one with
the maximum sum.

Maintain the sum of the current window:
- Add the new element entering from the right.
- Remove the element leaving from the left.
- Track the maximum window sum.

Finally, divide the maximum sum by k.

-------------------------------------------------------
*/

class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        int windowSum = 0;

        for (int i = 0; i < k; i++)
            windowSum += nums[i];

        int maxSum = windowSum;

        for (int i = k; i < nums.size(); i++) {
            windowSum += nums[i];
            windowSum -= nums[i - k];

            maxSum = max(maxSum, windowSum);
        }

        return (double)maxSum / k;
    }
};