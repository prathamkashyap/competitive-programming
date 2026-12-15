/*
-------------------------------------------------------
Problem 560. Subarray Sum Equals K

Approach : Prefix Sum + Hash Map
Pattern  : Arrays, Prefix Sum, Hashing

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
If prefix is the current prefix sum, the number of
subarrays ending here with sum k equals the frequency
of (prefix - k) among previously seen prefix sums.

Initialize freq[0] = 1.

-------------------------------------------------------
*/

import java.util.HashMap;
import java.util.Map;

class Solution {
    public int subarraySum(int[] nums, int k) {
        Map<Long, Integer> freq = new HashMap<>();
        freq.put(0L, 1);

        long prefix = 0;
        int count = 0;

        for (int x : nums) {
            prefix += x;

            count += freq.getOrDefault(prefix - k, 0);

            freq.put(prefix, freq.getOrDefault(prefix, 0) + 1);
        }

        return count;
    }
}