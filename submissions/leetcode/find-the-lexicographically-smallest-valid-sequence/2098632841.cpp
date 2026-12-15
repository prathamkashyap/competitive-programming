class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        vector<int> last(m, -1);

        // last[i] = latest possible position in word1
        // for word2[i] while matching word2[i...].
        int i = n - 1;
        int j = m - 1;

        while (i >= 0 && j >= 0) {
            if (word1[i] == word2[j]) {
                last[j] = i;
                j--;
            }
            i--;
        }

        vector<int> ans(m);
        bool usedMismatch = false;
        j = 0;

        for (i = 0; i < n && j < m; i++) {
            if (word1[i] == word2[j]) {
                ans[j++] = i;
            }
            else if (!usedMismatch &&
                     (j == m - 1 || i < last[j + 1])) {
                ans[j++] = i;
                usedMismatch = true;
            }
        }

        if (j != m)
            return {};

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 3302. Find the Lexicographically Smallest Valid Sequence

Approach : Greedy + Suffix Preprocessing
Pattern  : Greedy, String, Subsequence

Time      : O(n + m)
Aux Space : O(m)
Output    : O(m)

Key Insight:
word1 is the source and word2 is the target. Select a
subsequence of word1 that matches word2 with at most one
mismatching character. Precompute from right to left
whether each remaining suffix of word2 can be matched
exactly. Then greedily choose the earliest possible index,
using the single mismatch only when the remaining suffix
can still be matched.
-------------------------------------------------------
*/
