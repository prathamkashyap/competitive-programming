/*
-------------------------------------------------------
Problem 334. Increasing Triplet Subsequence

Approach : Greedy
Pattern  : Two Minimums

Time      : O(n)
Aux Space : O(1)

Key Insight:
Maintain:
- `first`  = smallest value seen so far
- `second` = smallest value greater than `first`

If we find a number greater than `second`, then:

    first < second < current

Therefore, an increasing triplet exists.

-------------------------------------------------------
*/

class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        int first = INT_MAX;
        int second = INT_MAX;

        for (int num : nums) {
            if (num <= first) {
                first = num;
            }
            else if (num <= second) {
                second = num;
            }
            else {
                return true;
            }
        }

        return false;
    }
};