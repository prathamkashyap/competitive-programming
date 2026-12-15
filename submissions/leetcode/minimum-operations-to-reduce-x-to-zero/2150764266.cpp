/*
-------------------------------------------------------
Problem 1658. Minimum Operations to Reduce X to Zero

Approach : Sliding Window
Pattern  : Two Pointers, Subarray Sum

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Removing elements from the two ends leaves a contiguous
subarray in the middle.

If the total sum is S, then the remaining subarray must
have sum:

    target = S - x

To minimize removals, maximize the length of this
remaining subarray.

Since all elements are positive, use a sliding window
to find the longest subarray with sum == target.

Answer:
    n - longestLength

-------------------------------------------------------
*/

class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = nums.size();

        long long total = 0;

        for (int num : nums)
            total += num;

        long long target = total - x;

        if (target < 0)
            return -1;

        if (target == 0)
            return n;

        int left = 0;
        int longest = -1;
        long long sum = 0;

        for (int right = 0; right < n; right++) {
            sum += nums[right];

            while (left <= right && sum > target) {
                sum -= nums[left++];
            }

            if (sum == target)
                longest = max(longest, right - left + 1);
        }

        return longest == -1 ? -1 : n - longest;
    }
};