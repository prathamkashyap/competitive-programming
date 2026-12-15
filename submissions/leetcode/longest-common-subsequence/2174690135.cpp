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

#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        if (text2.size() > text1.size()) {
            swap(text1, text2);
        }

        int m = text1.size();
        int n = text2.size();

        vector<int> dp(n + 1, 0);

        for (int i = 1; i <= m; i++) {
            int prev = 0;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (text1[i - 1] == text2[j - 1]) {
                    dp[j] = prev + 1;
                } else {
                    dp[j] = max(dp[j], dp[j - 1]);
                }

                prev = temp;
            }
        }

        return dp[n];
    }
};