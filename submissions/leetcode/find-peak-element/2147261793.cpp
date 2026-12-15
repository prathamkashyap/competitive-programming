class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int low = 0;
        int high = nums.size() - 1;

        while (low < high) {
            int mid = low + (high - low) / 2;

            if (nums[mid] < nums[mid + 1])
                low = mid + 1;
            else
                high = mid;
        }

        return low;
    }
};

/*
-------------------------------------------------------
Problem 162. Find Peak Element

Approach : Binary Search
Pattern  : Binary Search, Array

Time      : O(log n)
Aux Space : O(1)

Key Insight:
If nums[mid] < nums[mid + 1], we are on an increasing
slope, so at least one peak must exist to the right.
Otherwise, a peak exists at mid or somewhere to its left.
Continue until low == high; that index is a peak.

-------------------------------------------------------
*/