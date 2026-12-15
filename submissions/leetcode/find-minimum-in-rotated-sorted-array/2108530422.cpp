class Solution {
public:
    int findMin(vector<int>& nums) {
        // sort(nums.begin(), nums.end());
        // return nums[0];

        int low = 0;
        int high = nums.size()-1;

        int ans = INT_MAX;

        while (low <= high) {
            int mid = low + (high - low)/2;
            if (nums[low] <= nums[mid]) {
                ans = min(ans, nums[low]);
                low = mid + 1;
            } else {
                ans = min(ans, nums[mid]);
                high = mid - 1;
            }
        } 
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 153. Find Minimum in Rotated Sorted Array

Approach : Modified Binary Search
Pattern  : Binary Search, Rotated Sorted Array

Time      : O(log n)
Aux Space : O(1)

Key Insight:
At every step, if nums[low] <= nums[mid], the left half
is sorted, so nums[low] is the minimum of that half.
Otherwise, the rotation point lies between low and mid,
so nums[mid] is a candidate minimum. Record the candidate
and discard the corresponding half.

-------------------------------------------------------
*/