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
public:
    long long minSumSquareDiff(vector<int>& nums1,
                               vector<int>& nums2,
                               int k1, int k2) {
        int n = nums1.size();
        long long k = 1LL * k1 + k2;

        vector<int> diff(n);
        long long total = 0;
        int maxDiff = 0;

        for (int i = 0; i < n; i++) {
            diff[i] = abs(nums1[i] - nums2[i]);
            total += diff[i];
            maxDiff = max(maxDiff, diff[i]);
        }

        if (total <= k)
            return 0;

        int left = 0;
        int right = maxDiff;

        while (left < right) {
            int mid = left + (right - left) / 2;
            long long needed = 0;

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

        long long remaining = k;

        for (int& d : diff) {
            if (d > left) {
                remaining -= d - left;
                d = left;
            }
        }

        for (int& d : diff) {
            if (remaining == 0)
                break;

            if (d == left) {
                d--;
                remaining--;
            }
        }

        long long ans = 0;

        for (int d : diff)
            ans += 1LL * d * d;

        return ans;
    }
};