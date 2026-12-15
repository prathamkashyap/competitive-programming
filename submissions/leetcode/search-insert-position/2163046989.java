/*
-------------------------------------------------------
Problem 35. Search Insert Position

Approach : Binary Search
Pattern  : Binary Search, Lower Bound

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Find the first position where nums[i] >= target.

If nums[mid] < target, move right.
Otherwise, keep mid as a possible answer and move left.

When the search ends, left is the insertion position.

-------------------------------------------------------
*/

class Solution {
    public int searchInsert(int[] nums, int target) {
        int left = 0;
        int right = nums.length;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] < target)
                left = mid + 1;
            else
                right = mid;
        }

        return left;
    }
}