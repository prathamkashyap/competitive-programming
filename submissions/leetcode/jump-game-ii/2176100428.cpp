/*
-------------------------------------------------------
Problem 45. Jump Game II

Approach : Greedy
Pattern  : Arrays, Reachability

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the farthest reachable index.

When i reaches currentEnd, use one more jump
and extend the current range to farthest.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int jump(vector<int>& nums) {
        int jumps = 0;
        int currentEnd = 0;
        int farthest = 0;
        int n = nums.size();

        for (int i = 0; i < n - 1; i++) {
            farthest = max(farthest, i + nums[i]);

            if (i == currentEnd) {
                jumps++;
                currentEnd = farthest;
            }
        }

        return jumps;
    }
};