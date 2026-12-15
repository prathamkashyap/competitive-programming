// -------------------------------------------------------
// Problem 139. Word Break

// Approach : Dynamic Programming
// Pattern  : String, DP, Hashing

// Time      : O(n³)
// Aux Space : O(n + m)
// Output    : O(1)

// Key Insight:
// Let dp[i] indicate whether the prefix s[0...i-1] can be
// segmented into dictionary words. For each position i,
// try every possible previous split j. If dp[j] is true
// and s[j...i-1] exists in the dictionary, then dp[i] is
// true.

// -------------------------------------------------------

class Solution {
    public boolean wordBreak(String s, List<String> wordDict) {
        Set<String> words = new HashSet<>(wordDict);
        int n = s.length();
        boolean[] dp = new boolean[n+1];
        dp[0] = true;

        for (int i = 1; i <= n; i++)  {
            for (int j = 0; j < i; j++) {
                if (dp[j] && words.contains(s.substring(j,i))) {
                    dp[i] = true;
                    break;
                }
            }
        }
        return dp[n];
    }
}