/*
-------------------------------------------------------
Problem 34. Find First and Last Position of Element in
Sorted Array

Approach : Binary Search
Pattern  : Lower Bound, Upper Bound

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Use two binary searches:

1. lowerBound -> first index where nums[i] >= target
2. upperBound -> first index where nums[i] > target

If lowerBound does not point to target, return {-1, -1}.

Otherwise:
    first = lowerBound
    last  = upperBound - 1

-------------------------------------------------------
*/

class Solution {
    private int lowerBound(int[] nums, int target) {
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

    private int upperBound(int[] nums, int target) {
        int left = 0;
        int right = nums.length;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] <= target)
                left = mid + 1;
            else
                right = mid;
        }

        return left;
    }

    public int[] searchRange(int[] nums, int target) {
        int first = lowerBound(nums, target);

        if (first == nums.length || nums[first] != target)
            return new int[]{-1, -1};

        int last = upperBound(nums, target) - 1;

        return new int[]{first, last};
    }
}