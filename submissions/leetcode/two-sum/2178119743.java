// class Solution {
//     public int[] twoSum(int[] nums, int target) {
//         int size = nums.length;
//         for (int i=0; i<size; i++) {
//             for (int j=i+1; j<size; j++) {
//                 if ((nums[i]+nums[j]) == target) {
//                     int[] ans = {i, j};
//                     return new int[]{i, j};
//                     // return ans;
//                 }
//             }
//         }
//         return new int[]{-1, -1};
//     }
// }

/*
-------------------------------------------------------
Problem 1. Two Sum

Approach : Hash Map
Pattern  : Arrays, Hashing

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
For each number x, search for target - x in the map.
If found, return both indices.
Otherwise, store x and its index.

-------------------------------------------------------
*/

import java.util.HashMap;
import java.util.Map;

class Solution {
    public int[] twoSum(int[] nums, int target) {
        Map<Integer, Integer> map = new HashMap<>();

        for (int i = 0; i < nums.length; i++) {
            int complement = target - nums[i];

            if (map.containsKey(complement)) {
                return new int[]{map.get(complement), i};
            }

            map.put(nums[i], i);
        }

        return new int[0];
    }
}