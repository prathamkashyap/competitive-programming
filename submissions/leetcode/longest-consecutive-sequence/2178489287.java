/*
-------------------------------------------------------
Problem 128. Longest Consecutive Sequence

Approach : Hash Set
Pattern  : Arrays, Sequence Expansion

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
Start a sequence only if x - 1 is absent.
Extend it while consecutive elements exist.

-------------------------------------------------------
*/

import java.util.HashSet;
import java.util.Set;

class Solution {
    public int longestConsecutive(int[] nums) {
        Set<Integer> set = new HashSet<>();

        for (int x : nums) {
            set.add(x);
        }

        int longest = 0;

        for (int x : set) {
            // Start only at the beginning of a sequence.
            if (set.contains(x - 1)) {
                continue;
            }

            int current = x;
            int length = 1;

            while (set.contains(current + 1)) {
                current++;
                length++;
            }

            longest = Math.max(longest, length);
        }

        return longest;
    }
}