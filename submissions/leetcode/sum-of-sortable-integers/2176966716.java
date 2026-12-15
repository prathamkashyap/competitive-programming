/*
-------------------------------------------------------
Problem 3886. Sum of Sortable Integers

Approach : Divisor Enumeration + Prefix/Suffix Arrays
Pattern  : Arrays, Sorting, Mathematical Enumeration

Time      : O(n + sigma(n))
Aux Space : O(n)

Key Insight:
A block can be sorted by cyclic rotation if its
circular sequence has at most one strict descent.

Also, every element before a block must be <= every
element from that block onward.

sigma(n) = sum of all positive divisors of n.

-------------------------------------------------------
*/

class Solution {
    public int sortableIntegers(int[] nums) {
        int n = nums.length;

        int[] prefMax = new int[n + 1];
        for (int i = 0; i < n; i++) {
            prefMax[i + 1] = Math.max(prefMax[i], nums[i]);
        }

        int[] suffMin = new int[n + 1];
        suffMin[n] = 1_000_000_000;

        for (int i = n - 1; i >= 0; i--) {
            suffMin[i] = Math.min(nums[i], suffMin[i + 1]);
        }

        int[] prefDrop = new int[n];

        for (int i = 1; i < n; i++) {
            prefDrop[i] = prefDrop[i - 1]
                        + (nums[i - 1] > nums[i] ? 1 : 0);
        }

        int ans = 0;

        for (int d = 1; d <= n / d; d++) {
            if (n % d == 0) {
                if (check(nums, prefMax, suffMin, prefDrop, d)) {
                    ans += d;
                }

                int other = n / d;

                if (other != d &&
                    check(nums, prefMax, suffMin, prefDrop, other)) {
                    ans += other;
                }
            }
        }

        return ans;
    }

    private boolean check(
        int[] nums,
        int[] prefMax,
        int[] suffMin,
        int[] prefDrop,
        int k
    ) {
        int n = nums.length;

        for (int start = 0; start < n; start += k) {
            int end = start + k - 1;

            int drops = prefDrop[end] - prefDrop[start];

            if (nums[end] > nums[start]) {
                drops++;
            }

            if (drops > 1 || prefMax[start] > suffMin[start]) {
                return false;
            }
        }

        return true;
    }
}