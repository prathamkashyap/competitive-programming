/*
-------------------------------------------------------
Problem 139. Word Break

Approach : Dynamic Programming + Hash Set
Pattern  : String, DP

Time      : O(n * L^2)
Aux Space : O(n + D)

Key Insight:
dp[i] indicates whether s[0...i-1] can be segmented.

If dp[j] is true and s[j...i-1] exists in the
dictionary, dp[i] becomes true.

L = maximum dictionary word length
D = total characters in the dictionary

-------------------------------------------------------
*/

#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> words(wordDict.begin(), wordDict.end());
        int n = s.size(), maxLen = 0;

        for (const string& word : wordDict) {
            maxLen = max(maxLen, (int)word.size());
        }

        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = max(0, i - maxLen); j < i; j++) {
                if (dp[j] && words.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};