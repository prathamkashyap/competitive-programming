class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int n = nums.size();
        int low = 0, high = n - 1;
        int ans = n;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            
            if (nums[mid] >= target) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 35. Search Insert Position

Approach : Binary Search
Pattern  : Sorted Array, Lower Bound

Time      : O(log n)
Aux Space : O(1)

Key Insight:
Find the first index whose value is greater than or equal
to target. If target exists, this is its index. Otherwise,
this is exactly the position where target should be inserted
while keeping the array sorted.

-------------------------------------------------------
*/