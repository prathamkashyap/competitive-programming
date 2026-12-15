// class Solution {
// public:
//     int minDistance(string word1, string word2) {
//         int m = word1.size();
//         int n = word2.size();

//         vector<int> dp(n+1);

//         // Convert empty word1 to word2 prefix.
//         for (int j=0; j<=n; j++) {
//             dp[j] = j;
//         }

//         for (int i=1; i<=m; i++) {
//             int prev = dp[0];

//             // Convert word1 prefix of length i to empty string.
//             dp[0] = i;

//             for (int j=1; j <= n; j++) {
//                 int temp = dp[j];

//                 if (word1[i-1] == word2[j-1]) {
//                     dp[j] = prev;
//                 } else {
//                     dp[j] = 1 + min({
//                         dp[j-1], // Insert
//                         dp[j],   // Delete
//                         prev     // Replace
//                     });
//                 }
//                 prev = temp;
//             }
//         }

//         return dp[n];
//     }
// };

/*
-------------------------------------------------------
Problem 72. Edit Distance

Approach : Dynamic Programming (Space Optimized)
Pattern  : 2D DP, String Transformation

Time      : O(m * n)
Aux Space : O(n)

Key Insight:
dp[j] represents the minimum operations required to
convert the first `i` characters of word1 into the
first `j` characters of word2.

If the current characters match:

    dp[j] = previous dp[j - 1]

Otherwise, consider three operations:

1. Insert:
       dp[j - 1] + 1

2. Delete:
       previous dp[j] + 1

3. Replace:
       previous dp[j - 1] + 1

Therefore:

    dp[j] = 1 + min(insert, delete, replace)

Only the previous row is required, so we use a
one-dimensional DP array.

-------------------------------------------------------
*/

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();

        vector<int> dp(n + 1);

        // Convert empty word1 to word2 prefix
        for (int j=0; j <= n; j++) {
            dp[j] = j;
        }

        for (int i=1; i <= m; i++) {
            int prev = dp[0];

            // Convert word1 prefix of length i to empty string.
            dp[0] = i;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (word1[i - 1] == word2[j - 1]) {
                    dp[j] = prev;
                }
                else {
                    dp[j] = 1 + min({
                        dp[j - 1],  // Insert
                        dp[j],      // Delete
                        prev        // Replace
                    });
                }

                prev = temp;
            }
        }

        return dp[n];
    }
};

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

If the current characters match:

    dp[j] = previous diagonal

Otherwise, consider three operations:

1. Insert:
       dp[j - 1] + 1

2. Delete:
       previous dp[j] + 1

3. Replace:
       previous diagonal + 1

So:

    dp[j] = 1 + min(insert, delete, replace)

Only the previous row is needed, so we use a 1D DP
array. 'prev' stores the previous diagonal value.

-------------------------------------------------------
*/