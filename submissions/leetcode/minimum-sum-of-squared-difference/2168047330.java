/*
-------------------------------------------------------
Problem 2333. Minimum Sum of Squared Difference

Approach : Greedy + Binary Search on Answer
Pattern  : Array, Greedy, Binary Search

Time      : O(n log D)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Combine both operation budgets:

    K = k1 + k2

Binary-search the minimum achievable maximum difference
D. For a candidate limit x, the required operations are:

    sum(max(0, diff[i] - x))

After finding the minimum feasible limit:
- Reduce every difference greater than the limit.
- Spend remaining operations reducing differences
  equal to the limit by one.
- Calculate the sum of squares.

-------------------------------------------------------
*/

class Solution {
    public long minSumSquareDiff(int[] nums1, int[] nums2,
                                 int k1, int k2) {
        int n = nums1.length;
        long k = (long) k1 + k2;

        int[] diff = new int[n];
        long total = 0;
        int maxDiff = 0;

        for (int i = 0; i < n; i++) {
            diff[i] = Math.abs(nums1[i] - nums2[i]);
            total += diff[i];
            maxDiff = Math.max(maxDiff, diff[i]);
        }

        if (total <= k)
            return 0;

        int left = 0;
        int right = maxDiff;

        while (left < right) {
            int mid = left + (right - left) / 2;
            long needed = 0;

            for (int d : diff) {
                if (d > mid)
                    needed += d - mid;

                if (needed > k)
                    break;
            }

            if (needed <= k)
                right = mid;
            else
                left = mid + 1;
        }

        long remaining = k;

        for (int i = 0; i < n; i++) {
            if (diff[i] > left) {
                remaining -= diff[i] - left;
                diff[i] = left;
            }
        }

        for (int i = 0; i < n && remaining > 0; i++) {
            if (diff[i] == left) {
                diff[i]--;
                remaining--;
            }
        }

        long ans = 0;

        for (int d : diff)
            ans += (long) d * d;

        return ans;
    }
}