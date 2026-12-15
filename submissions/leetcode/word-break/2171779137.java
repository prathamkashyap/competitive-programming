/*
-------------------------------------------------------
Problem 139. Word Break

Approach : Dynamic Programming + Hash Set
Pattern  : String, DP

Time      : O(n * L^2)
Aux Space : O(n + D)

Key Insight:
dp[i] indicates whether s[0...i-1] can be segmented.

If dp[j] is true and s.substring(j, i) exists in
the dictionary, dp[i] becomes true.

L = maximum dictionary word length
D = total characters in the dictionary

-------------------------------------------------------
*/

import java.util.HashSet;
import java.util.List;
import java.util.Set;

class Solution {
    public boolean wordBreak(String s, List<String> wordDict) {
        Set<String> words = new HashSet<>(wordDict);
        int n = s.length(), maxLen = 0;

        for (String word : wordDict) {
            maxLen = Math.max(maxLen, word.length());
        }

        boolean[] dp = new boolean[n + 1];
        dp[0] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = Math.max(0, i - maxLen); j < i; j++) {
                if (dp[j] && words.contains(s.substring(j, i))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
}