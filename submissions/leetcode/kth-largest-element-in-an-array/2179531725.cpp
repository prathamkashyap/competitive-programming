/*
-------------------------------------------------------
Problem 215. Kth Largest Element in an Array

Approach : Randomized Quickselect
Pattern  : Arrays, Partitioning

Time      : O(n) expected, O(n^2) worst case
Aux Space : O(1)

Key Insight:
The kth largest element is at index n - k
in ascending sorted order.

Use three-way partitioning and search only the
partition containing the target index.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>
#include <random>

using namespace std;

class Solution {
    mt19937 rng{random_device{}()};

public:
    int findKthLargest(vector<int>& nums, int k) {
        int target = nums.size() - k;
        int left = 0;
        int right = nums.size() - 1;

        while (left <= right) {
            uniform_int_distribution<int> dist(left, right);
            int pivot = nums[dist(rng)];

            int lt = left;
            int i = left;
            int gt = right;

            while (i <= gt) {
                if (nums[i] < pivot) {
                    swap(nums[lt], nums[i]);
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    swap(nums[i], nums[gt]);
                    gt--;
                } else {
                    i++;
                }
            }

            if (target < lt) {
                right = lt - 1;
            } else if (target > gt) {
                left = gt + 1;
            } else {
                return pivot;
            }
        }

        return -1;
    }
};