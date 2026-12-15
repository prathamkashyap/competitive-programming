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

import java.util.ArrayList;
import java.util.List;

class Solution {
    public List<Integer> targetIndices(int[] nums, int target) {
        int less = 0;
        int equal = 0;

        for (int x : nums) {
            if (x < target) {
                less++;
            } else if (x == target) {
                equal++;
            }
        }

        List<Integer> ans = new ArrayList<>();

        for (int i = less; i < less + equal; i++) {
            ans.add(i);
        }

        return ans;
    }
}