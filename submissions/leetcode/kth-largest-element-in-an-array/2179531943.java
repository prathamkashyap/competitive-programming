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

import java.util.Random;

class Solution {
    private final Random random = new Random();

    public int findKthLargest(int[] nums, int k) {
        int target = nums.length - k;
        int left = 0;
        int right = nums.length - 1;

        while (left <= right) {
            int pivot = nums[left + random.nextInt(right - left + 1)];

            int lt = left;
            int i = left;
            int gt = right;

            while (i <= gt) {
                if (nums[i] < pivot) {
                    swap(nums, lt, i);
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    swap(nums, i, gt);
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

    private void swap(int[] nums, int i, int j) {
        int temp = nums[i];
        nums[i] = nums[j];
        nums[j] = temp;
    }
}