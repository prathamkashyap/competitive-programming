/*
-------------------------------------------------------
Problem 416. Partition Equal Subset Sum

Approach : Dynamic Programming
Pattern  : 0/1 Knapsack, Subset Sum

Time      : O(n * target)
Aux Space : O(target)

Key Insight:
The total sum must be even.

Find whether a subset has sum total / 2.
Iterate sums backward to use each number only once.

-------------------------------------------------------
*/

#include <vector>
#include <numeric>

using namespace std;

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);

        if (total % 2 != 0) {
            return false;
        }

        int target = total / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;

        for (int x : nums) {
            for (int s = target; s >= x; s--) {
                dp[s] = dp[s] || dp[s - x];
            }

            if (dp[target]) {
                return true;
            }
        }

        return dp[target];
    }
};