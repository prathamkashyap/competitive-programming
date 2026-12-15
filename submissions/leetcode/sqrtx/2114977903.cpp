/*
-------------------------------------------------------
Problem 69. Sqrt(x)

Approach : Binary Search
Pattern  : Search on Answer

Time      : O(log x)
Aux Space : O(1)

Key Insight:
Find the largest integer `mid` such that:

    mid * mid <= x

If mid² is smaller than or equal to x, mid can be
a possible answer, so search to the right.

Otherwise, search to the left.

Use `mid <= x / mid` instead of `mid * mid <= x`
to avoid integer overflow.

-------------------------------------------------------
*/

class Solution {
public:
    int mySqrt(int x) {
        if (x < 2)
            return x;

        int low = 1;
        int high = x;
        int ans = 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (mid <= x / mid) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return ans;
    }
};