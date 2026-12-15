/*
-------------------------------------------------------
Problem 2089. Find Target Indices After Sorting Array

Approach : Counting
Pattern  : Arrays

Time      : O(n)
Aux Space : O(1), excluding output

Key Insight:
Elements smaller than target appear before it after
sorting. Equal elements occupy consecutive indices.

-------------------------------------------------------
*/

#include <vector>

using namespace std;

class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int less = 0;
        int equal = 0;

        for (int x : nums) {
            if (x < target) {
                less++;
            } else if (x == target) {
                equal++;
            }
        }

        vector<int> ans;

        for (int i = less; i < less + equal; i++) {
            ans.push_back(i);
        }

        return ans;
    }
};