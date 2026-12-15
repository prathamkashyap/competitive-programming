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

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();

        int zero = find(nums.begin(), nums.end(), 0)
                   - nums.begin();

        auto check = [&](int step) -> bool {
            for (int i = 1; i < n; i++) {
                int prev = (zero + (i - 1) * step + n) % n;
                int curr = (zero + i * step + n) % n;

                if (nums[prev] > nums[curr]) {
                    return false;
                }
            }

            return true;
        };

        int ans = 2 * n + 5;

        if (check(1)) {
            ans = min(ans, zero);
            ans = min(ans, n - zero + 2);
        }

        if (check(-1)) {
            ans = min(ans, zero + 2);
            ans = min(ans, n - zero);
        }

        return ans == 2 * n + 5 ? -1 : ans;
    }
};