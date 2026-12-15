class Solution {
public:
    int stoneGameVIII(vector<int>& stones) {
        int n = stones.size();

        vector<int> prefix(n);
        prefix[0] = stones[0];

        for (int i=1; i<n; i++) {
            prefix[i] = prefix[i-1] + stones[i];
        }

        int best = prefix[n-1];

        for (int i = n-2; i>=1; i--) {
            best = max(best, prefix[i] - best);
        }

        return best;
    }
};

/*
-------------------------------------------------------
Problem 1872. Stone Game VIII

Approach : Dynamic Programming
Pattern  : Game Theory / Prefix Sum / State Optimization

Time      : O(n)
Aux Space : O(1)

Key Insight:
After Alice makes the first move, every subsequent move
can be represented by choosing a prefix sum.

Let prefix[i] be the sum of the first i stones.

If the current player chooses prefix[i], the remaining
game can be represented by the best score difference
obtainable from that point onward.

The recurrence can be written as:

    dp[i] = max(dp[i + 1], prefix[i] - dp[i + 1])

However, after rearranging the game-state formulation,
we can maintain only the best future value:

    best = max(best, prefix[i] - best)

We start from the final prefix sum because the game must
eventually consume all stones.

-------------------------------------------------------
*/