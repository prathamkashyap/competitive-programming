class Solution {
  public:
    int search(vector<int>& nums, int target) {
      int left = 0, right = nums.size() - 1;
      while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) 
          return mid;
        if (nums[left] <= nums[mid]) {
          if (nums[left] <= target && target < nums[mid]) {
            right = mid - 1;
          }
          else {
            left = mid + 1;
          }
        }
        else {
          if (nums[mid] < target && target <= nums[right]) {
            left = mid + 1;
          }
          else {
            right = mid - 1;
          }
        }
      }
      return -1;
    }
};

/*
-------------------------------------------------------
Problem 33. Search in Rotated Sorted Array

Approach : Modified Binary Search
Pattern  : Binary Search, Rotated Array

Time      : O(log n)
Aux Space : O(1)

Key Insight:
At least one half of the current search range is always
sorted. Determine which half is sorted, then check whether
the target lies inside that sorted range. If it does, search
that half; otherwise, search the other half.

-------------------------------------------------------
*/