/*
-------------------------------------------------------
Problem 1143. Longest Common Subsequence

Approach : Dynamic Programming
Pattern  : String DP, LCS

Time      : O(m * n)
Aux Space : O(min(m, n))

Key Insight:
If characters match, extend the previous diagonal.
Otherwise, take the maximum of the top and left states.

Use a 1D DP array and preserve the previous diagonal
before overwriting each state.

-------------------------------------------------------
*/

class Solution {
    public int longestCommonSubsequence(String text1, String text2) {
        if (text2.length() > text1.length()) {
            String temp = text1;
            text1 = text2;
            text2 = temp;
        }

        int m = text1.length();
        int n = text2.length();

        int[] dp = new int[n + 1];

        for (int i = 1; i <= m; i++) {
            int prev = 0;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (text1.charAt(i - 1) == text2.charAt(j - 1)) {
                    dp[j] = prev + 1;
                } else {
                    dp[j] = Math.max(dp[j], dp[j - 1]);
                }

                prev = temp;
            }
        }

        return dp[n];
    }
}