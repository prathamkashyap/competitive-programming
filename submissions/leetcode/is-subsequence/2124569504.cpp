/*
-------------------------------------------------------
Problem 392. Is Subsequence

Approach : Two Pointers
Pattern  : Greedy / String Traversal

Time      : O(n)
Aux Space : O(1)

Key Insight:
Traverse `t` while maintaining a pointer `j` into `s`.
Whenever the current characters match, advance `j`.

If `j` reaches the length of `s`, all characters of `s`
have been matched in order, so `s` is a subsequence of `t`.

-------------------------------------------------------
*/

class Solution {
public:
    bool isSubsequence(string s, string t) {
        int j = 0;

        for (int i = 0; i < t.size() && j < s.size(); i++) {
            if (t[i] == s[j])
                j++;
        }

        return j == s.size();
    }
};