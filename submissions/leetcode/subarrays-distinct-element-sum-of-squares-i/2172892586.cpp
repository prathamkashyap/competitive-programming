/*
-------------------------------------------------------
Problem 2913. Subarrays Distinct Element Sum of Squares I

Approach : Enumeration + Hash Set
Pattern  : Arrays, Hashing

Time      : O(n^2) expected
Aux Space : O(n)

Key Insight:
Fix the starting index i and extend the subarray
one element at a time.

The set maintains distinct elements in nums[i...j].
Add the square of the set size to the answer.

-------------------------------------------------------
*/

#include <vector>
#include <unordered_set>

using namespace std;

class Solution {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            unordered_set<int> distinct;

            for (int j = i; j < n; j++) {
                distinct.insert(nums[j]);
                int count = distinct.size();
                ans += count * count;
            }
        }

        return ans;
    }
};