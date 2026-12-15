/*
-------------------------------------------------------
Problem 3644. Maximum K to Sort a Permutation

Approach : Bit Manipulation
Pattern  : Bitwise AND, Permutations

Time      : O(n)
Aux Space : O(1)

Key Insight:
For every misplaced element, k must be a subset
of its set bits.

AND all elements where nums[i] != i to obtain
the maximum valid k.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int sortPermutation(vector<int>& nums) {
        int ans = -1;

        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] != i) {
                ans &= nums[i];
            }
        }

        return max(ans, 0);
    }
};