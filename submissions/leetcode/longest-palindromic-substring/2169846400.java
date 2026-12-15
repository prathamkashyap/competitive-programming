/*
-------------------------------------------------------
Problem 5. Longest Palindromic Substring

Approach : Expand Around Center
Pattern  : Two Pointers, Palindrome Expansion

Time      : O(n^2)
Aux Space : O(1)
Output    : O(n)

Key Insight:
Every palindrome has a center.

For each index i, consider two cases:
1. Odd-length palindrome  -> expand from (i, i)
2. Even-length palindrome -> expand from (i, i + 1)

Expand while the characters on both sides match.
Keep track of the longest palindrome found.

-------------------------------------------------------
*/

class Solution {
    public String longestPalindrome(String s) {
        int n = s.length();

        if (n < 2)
            return s;

        int start = 0;
        int maxLength = 1;

        for (int i = 0; i < n; i++) {
            int len1 = expand(s, i, i);
            int len2 = expand(s, i, i + 1);

            int len = Math.max(len1, len2);

            if (len > maxLength) {
                maxLength = len;
                start = i - (len - 1) / 2;
            }
        }

        return s.substring(start, start + maxLength);
    }

    private int expand(String s, int left, int right) {
        while (left >= 0 && right < s.length() &&
               s.charAt(left) == s.charAt(right)) {
            left--;
            right++;
        }

        return right - left - 1;
    }
}