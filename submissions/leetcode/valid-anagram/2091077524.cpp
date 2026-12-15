/*

-------------------------------------------------------
Problem 242. Valid Anagram

Approach : Frequency Counting
Pattern  : Hashing, String

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Since the strings contain only lowercase English
letters, use a frequency array of size 26. Increment
the count for each character in the first string and
decrement it for the corresponding character in the
second string. If all counts are zero at the end, the
strings are anagrams.

-------------------------------------------------------

*/

class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.length() != t.length()) return false;

        vector<int> count(26, 0);

        for (int i = 0; i < s.length(); i++) {
            count[s[i] - 'a']++;
            count[t[i] - 'a']--;
        }

        for (int c : count) {
            if (c != 0) return false;
        }
        return true;
    }
};
