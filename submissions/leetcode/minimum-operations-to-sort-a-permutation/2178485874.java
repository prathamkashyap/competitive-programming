/*
-------------------------------------------------------
Problem 3942. Minimum Operations to Sort a Permutation

Approach : Greedy + Case Analysis
Pattern  : Arrays, Cyclic Traversal

Time      : O(n)
Aux Space : O(1)

Key Insight:
Only rotations of the original array and its reversal
are reachable.

Check whether traversing from 0 in either cyclic
direction produces increasing values.

-------------------------------------------------------
*/

class Solution {
    public int minOperations(int[] nums) {
        int n = nums.length;
        int zero = 0;

        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                zero = i;
                break;
            }
        }

        int ans = 2 * n + 5;

        if (check(nums, zero, 1)) {
            ans = Math.min(ans, zero);
            ans = Math.min(ans, n - zero + 2);
        }

        if (check(nums, zero, -1)) {
            ans = Math.min(ans, zero + 2);
            ans = Math.min(ans, n - zero);
        }

        return ans == 2 * n + 5 ? -1 : ans;
    }

    private boolean check(int[] nums, int zero, int step) {
        int n = nums.length;

        for (int i = 1; i < n; i++) {
            int prev = (zero + (i - 1) * step + n) % n;
            int curr = (zero + i * step + n) % n;

            if (nums[prev] > nums[curr]) {
                return false;
            }
        }

        return true;
    }
}