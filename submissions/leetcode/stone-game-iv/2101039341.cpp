class Solution {
public:
    bool winnerSquareGame(int n) {
        vector<bool> dp(n + 1, false);

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j * j <= i; j++) {
                if (!dp[i - j * j]) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};

/*

-------------------------------------------------------
Problem 1510. Stone Game IV

Approach : Dynamic Programming + Game Theory
Pattern  : Minimax / Winning-State DP

Time      : O(n√n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
dp[i] represents whether the current player can force a
win with i stones. A player wins if they can remove a
perfect square and leave the opponent in a losing state.
Therefore dp[i] is true whenever there exists a square
j² <= i for which dp[i-j²] is false.

-------------------------------------------------------

*/