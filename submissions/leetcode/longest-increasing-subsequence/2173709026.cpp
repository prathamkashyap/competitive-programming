/*
-------------------------------------------------------
Problem 300. Longest Increasing Subsequence

Approach : Greedy + Binary Search
Pattern  : LIS, Patience Sorting

Time      : O(n log n)
Aux Space : O(n)
Output    : Length of the LIS

Key Insight:
tails[i] stores the smallest possible tail of an
increasing subsequence of length i + 1.

Use lower_bound to find the first element >= x.
Replace it, or append x if no such element exists.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;

        for (int x : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), x);

            if (it == tails.end()) {
                tails.push_back(x);
            } else {
                *it = x;
            }
        }

        return tails.size();
    }
};