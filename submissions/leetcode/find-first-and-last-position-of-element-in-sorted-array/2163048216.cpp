class Solution {
public:
    int firstPosition(vector<int>& nums, int target) {
        int low = 0, high = nums.size() - 1;
        int ans = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (nums[mid] >= target) {
                if (nums[mid] == target)
                    ans = mid;

                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return ans;
    }

    int lastPosition(vector<int>& nums, int target) {
        int low = 0, high = nums.size() - 1;
        int ans = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (nums[mid] <= target) {
                if (nums[mid] == target)
                    ans = mid;

                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return ans;
    }

    vector<int> searchRange(vector<int>& nums, int target) {
        return {firstPosition(nums, target),
                lastPosition(nums, target)};
    }
};

/*
-------------------------------------------------------
Problem 34. Find First and Last Position of Element

Approach : Binary Search × 2
Pattern  : Binary Search, Lower Bound, Upper Bound

Time      : O(log n)
Aux Space : O(1)

Key Insight:
Run binary search twice. For the first occurrence, whenever
nums[mid] >= target, continue searching left. For the last
occurrence, whenever nums[mid] <= target, continue searching
right.

-------------------------------------------------------
*/