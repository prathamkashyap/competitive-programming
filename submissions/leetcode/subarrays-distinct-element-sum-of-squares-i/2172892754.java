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

import java.util.HashSet;
import java.util.List;
import java.util.Set;

class Solution {
    public int sumCounts(List<Integer> nums) {
        int n = nums.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            Set<Integer> distinct = new HashSet<>();

            for (int j = i; j < n; j++) {
                distinct.add(nums.get(j));
                int count = distinct.size();
                ans += count * count;
            }
        }

        return ans;
    }
}