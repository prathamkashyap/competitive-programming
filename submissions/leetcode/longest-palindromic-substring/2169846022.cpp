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
public:
    string longestPalindrome(string s) {
        int n = s.size();

        if (n < 2)
            return s;

        int start = 0;
        int maxLength = 1;

        auto expand = [&](int left, int right) {
            while (left >= 0 && right < n &&
                   s[left] == s[right]) {
                left--;
                right++;
            }

            int length = right - left - 1;

            if (length > maxLength) {
                maxLength = length;
                start = left + 1;
            }
        };

        for (int i = 0; i < n; i++) {
            expand(i, i);
            expand(i, i + 1);
        }

        return s.substr(start, maxLength);
    }
};