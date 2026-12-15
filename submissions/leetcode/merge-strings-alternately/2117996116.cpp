/*
-------------------------------------------------------
Problem 1768. Merge Strings Alternately

Approach : Two Pointers
Pattern  : String Traversal

Time      : O(m + n)
Aux Space : O(m + n)

Key Insight:
Use one pointer for each string.

At every step:
- Take a character from word1 if available.
- Take a character from word2 if available.

If one string is exhausted first, the remaining
characters of the other string are appended directly.

-------------------------------------------------------
*/

class Solution {
public:
    string mergeAlternately(string word1, string word2) {
        string result;

        int i = 0;
        int j = 0;

        while (i < word1.size() || j < word2.size()) {
            if (i < word1.size())
                result += word1[i++];

            if (j < word2.size())
                result += word2[j++];
        }

        return result;
    }
};