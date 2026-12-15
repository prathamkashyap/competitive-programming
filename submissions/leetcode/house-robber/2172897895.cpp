/* 
cleanest O(n) solution. 
*/

// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         int rob1=0, rob2 = 0;
//         int size = nums.size();
//         int temp;
//         for (int i=0; i<size; i++) {
//             temp = max(nums[i]+rob1, rob2);
//             rob1 = rob2;
//             rob2 = temp;
//         }
//         return rob2;

//     }
// };

// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         int prev2 = 0;
//         int prev1 = 0;

//         for (int money : nums) {
//             int current = max(prev1, prev2 + money);
//             prev2 = prev1;
//             prev1 = current;
//         }

//         return prev1;
//     }
// };


/*
-------------------------------------------------------
Problem 198. House Robber

Approach : Dynamic Programming (Space Optimized)
Pattern  : 1D DP, State Compression

Time      : O(n)
Aux Space : O(1)

Key Insight:
For every house, we have two choices:

1. Rob the current house:
       prev2 + nums[i]

2. Skip the current house:
       prev1

Therefore:

    current = max(prev1, prev2 + nums[i])

Only the previous two DP states are required, so the
entire DP array can be compressed into two variables.

-------------------------------------------------------
*/

/*
-------------------------------------------------------
Problem 198. House Robber

Approach : Dynamic Programming
Pattern  : 1D DP, Space Optimization

Time      : O(n)
Aux Space : O(1)

Key Insight:
At each house, choose between robbing it or skipping it.

Rob:  nums[i] + dp[i-2]
Skip: dp[i-1]

Maintain only the previous two DP states.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;

        for (int money : nums) {
            int curr = max(prev1, prev2 + money);
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
};