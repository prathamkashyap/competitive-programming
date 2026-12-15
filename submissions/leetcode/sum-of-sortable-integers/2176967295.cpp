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

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int sortableIntegers(vector<int>& nums) {
        int n = nums.size();

        vector<int> prefMax(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefMax[i + 1] = max(prefMax[i], nums[i]);
        }

        vector<int> suffMin(n + 1, 1000000000);
        for (int i = n - 1; i >= 0; i--) {
            suffMin[i] = min(nums[i], suffMin[i + 1]);
        }

        vector<int> prefDrop(n, 0);
        for (int i = 1; i < n; i++) {
            prefDrop[i] = prefDrop[i - 1]
                        + (nums[i - 1] > nums[i]);
        }

        auto check = [&](int k) -> bool {
            for (int start = 0; start < n; start += k) {
                int end = start + k - 1;

                int drops = prefDrop[end] - prefDrop[start];

                // Include the circular boundary.
                if (nums[end] > nums[start]) {
                    drops++;
                }

                if (drops > 1 ||
                    prefMax[start] > suffMin[start]) {
                    return false;
                }
            }

            return true;
        };

        int ans = 0;

        for (int d = 1; d <= n / d; d++) {
            if (n % d == 0) {
                if (check(d)) {
                    ans += d;
                }

                int other = n / d;

                if (other != d && check(other)) {
                    ans += other;
                }
            }
        }

        return ans;
    }
};