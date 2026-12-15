/*
-------------------------------------------------------
Problem 72. Edit Distance

Approach : Dynamic Programming + Space Optimization
Pattern  : String DP, 1D DP

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
dp[j] represents the minimum operations required to
convert the first i characters of word1 into the first
j characters of word2.

If characters match:
    dp[j] = previous diagonal

Otherwise:
    dp[j] = 1 + min(
        dp[j],     // Delete
        dp[j - 1], // Insert
        prev       // Replace
    )

'prev' stores the previous diagonal value, while
'temp' preserves the old dp[j] before overwriting it.

-------------------------------------------------------
*/

class Solution {
    public int minDistance(String word1, String word2) {
        int m = word1.length();
        int n = word2.length();

        int[] dp = new int[n + 1];

        for (int j = 0; j <= n; j++)
            dp[j] = j;

        for (int i = 1; i <= m; i++) {
            int prev = dp[0];
            dp[0] = i;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (word1.charAt(i - 1) == word2.charAt(j - 1)) {
                    dp[j] = prev;
                }
                else {
                    dp[j] = 1 + Math.min(
                        dp[j],
                        Math.min(dp[j - 1], prev)
                    );
                }

                prev = temp;
            }
        }

        return dp[n];
    }
}