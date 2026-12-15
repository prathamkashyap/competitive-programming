/*

Time Complexity
Building hash set: O(m), where m is the total number of dictionary words.
DP:
 - n starting positions.
 - Up to n ending positions.

Overall: O(n²) average.

Space Complexity
DP array: O(n)
Hash set: O(total dictionary size)

Overall: O(n + total dictionary size)

*/

class Solution {
public:
    int minExtraChar(string s, vector<string>& dictionary) {
        unordered_set<string> dict(dictionary.begin(), dictionary.end());

        int n = s.size();
        vector<int> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            dp[i] = dp[i + 1] + 1;

            string cur;
            for (int j = i; j < n; j++) {
                cur += s[j];

                if (dict.count(cur))
                    dp[i] = min(dp[i], dp[j + 1]);
            }
        }

        return dp[0];
    }
};