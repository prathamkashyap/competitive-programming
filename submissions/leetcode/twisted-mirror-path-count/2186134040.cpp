/*
-------------------------------------------------------
Problem : 3665. Twisted Mirror Path Count
Approach: Dynamic Programming + Space Optimization
Pattern : Grid DP / State Transition

Time      : O(m * n)
Aux Space : O(n)

Key Insight:
down[j] stores paths arriving from above.
right stores paths arriving from the left.

Empty cell: Both directions receive the sum.
Mirror    : Swap the two incoming path counts.

Invalid boundary reflections are naturally discarded.
-------------------------------------------------------
*/

#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1e9 + 7;

        int m = grid.size();
        int n = grid[0].size();

        vector<int> down(n, 0);
        down[0] = 1;

        for (int i = 0; i < m; i++) {
            int right = 0;

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    swap(right, down[j]);
                } else {
                    int ways = (right + down[j]) % MOD;

                    right = ways;
                    down[j] = ways;
                }
            }
        }

        return down[n - 1];
    }
};