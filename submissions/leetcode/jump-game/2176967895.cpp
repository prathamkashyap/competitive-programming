/*
-------------------------------------------------------
Problem 55. Jump Game

Approach : Greedy
Pattern  : Arrays, Reachability

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the farthest reachable index.

If i > farthest, the current index is unreachable.
Otherwise, extend reach using i + nums[i].

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    bool canJump(vector<int>& nums) {
        int farthest = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            if (i > farthest) {
                return false;
            }

            farthest = max(farthest, i + nums[i]);

            if (farthest >= n - 1) {
                return true;
            }
        }

        return true;
    }
};