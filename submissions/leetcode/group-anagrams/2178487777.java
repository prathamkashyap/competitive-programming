/*
-------------------------------------------------------
Problem 49. Group Anagrams

Approach : Hash Map + Sorting
Pattern  : Strings, Hashing

Time      : O(n * k log k)
Aux Space : O(n * k)

Key Insight:
Anagrams have the same sorted representation.
Use the sorted string as the hash map key and group
all strings that share that key.

n = number of strings
k = maximum string length

-------------------------------------------------------
*/

import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

class Solution {
    public List<List<String>> groupAnagrams(String[] strs) {
        Map<String, List<String>> groups = new HashMap<>();

        for (String s : strs) {
            char[] chars = s.toCharArray();
            Arrays.sort(chars);
            String key = new String(chars);

            groups.computeIfAbsent(
                key, k -> new ArrayList<>()
            ).add(s);
        }

        return new ArrayList<>(groups.values());
    }
}