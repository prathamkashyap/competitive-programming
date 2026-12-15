/*
Merge (Two Pointer) Approach
TC: O(m+n)
SC: O(m+n)
*/

/*
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();

        vector<int> merged;
        merged.reserve(m + n);

        int i = 0, j = 0;

        while (i < m && j < n) {
            if (nums1[i] <= nums2[j])
                merged.push_back(nums1[i++]);
            else
                merged.push_back(nums2[j++]);
        }

        while (i < m)
            merged.push_back(nums1[i++]);

        while (j < n)
            merged.push_back(nums2[j++]);

        int total = m + n;

        if (total % 2 == 1)
            return merged[total / 2];

        return (merged[total / 2 - 1] +
                merged[total / 2]) / 2.0;
    }
};
*/

/*
Binary Search on Sorted Arrays Approach
TC: O(min(m,n))
SC: O(1)
*/

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1,
                                  vector<int>& nums2) {
        if (nums1.size() > nums2.size())
            return findMedianSortedArrays(nums2, nums1);

        int m = nums1.size();
        int n = nums2.size();

        int low = 0;
        int high = m;

        while (low <= high) {
            int cut1 = low + (high - low) / 2;
            int cut2 = (m + n + 1) / 2 - cut1;

            int left1 = (cut1 == 0) ? INT_MIN : nums1[cut1 - 1];
            int right1 = (cut1 == m) ? INT_MAX : nums1[cut1];

            int left2 = (cut2 == 0) ? INT_MIN : nums2[cut2 - 1];
            int right2 = (cut2 == n) ? INT_MAX : nums2[cut2];

            if (left1 <= right2 && left2 <= right1) {
                if ((m + n) % 2 == 1)
                    return max(left1, left2);

                return (max(left1, left2) +
                        min(right1, right2)) / 2.0;
            }

            if (left1 > right2)
                high = cut1 - 1;
            else
                low = cut1 + 1;
        }

        return 0.0;
    }
};

/*
-------------------------------------------------------
Problem 4. Median of Two Sorted Arrays

Approach : Binary Search on Partition
Pattern  : Binary Search, Sorted Arrays

Time      : O(log(min(m, n)))
Aux Space : O(1)

Key Insight:
Partition both sorted arrays such that the left half contains
exactly half of the combined elements and every element on
the left is <= every element on the right. Binary search on
the smaller array to find the correct partition.

-------------------------------------------------------
*/