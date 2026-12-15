/*
-------------------------------------------------------
Problem 215. Kth Largest Element in an Array

Approach : Quickselect using std::nth_element
Pattern  : Selection Algorithm

Time      : Average O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
In zero-based ascending order, the k-th largest element
is located at index:

    n - k

std::nth_element rearranges the array so that the element
at this position is the same element that would be present
there after complete sorting.

Unlike sort(), it does not fully sort the array.

-------------------------------------------------------
*/

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int index = nums.size() - k;

        nth_element(nums.begin(),
                    nums.begin() + index,
                    nums.end());

        return nums[index];
    }
};