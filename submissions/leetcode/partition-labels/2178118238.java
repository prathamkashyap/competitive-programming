/*
-------------------------------------------------------
Problem 763. Partition Labels

Approach : Greedy
Pattern  : Strings, Last Occurrence

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the last occurrence of every character.

Extend the current partition's end to include the
last occurrence of every character encountered.

When i == end, finalize the partition.

-------------------------------------------------------
*/

import java.util.ArrayList;
import java.util.List;

class Solution {
    public List<Integer> partitionLabels(String s) {
        int[] last = new int[26];

        for (int i = 0; i < s.length(); i++) {
            last[s.charAt(i) - 'a'] = i;
        }

        List<Integer> ans = new ArrayList<>();
        int start = 0;
        int end = 0;

        for (int i = 0; i < s.length(); i++) {
            end = Math.max(end, last[s.charAt(i) - 'a']);

            if (i == end) {
                ans.add(end - start + 1);
                start = i + 1;
            }
        }

        return ans;
    }
}