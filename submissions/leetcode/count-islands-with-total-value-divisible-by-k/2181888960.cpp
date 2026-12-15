/*
-------------------------------------------------------
Problem : 3619. Count Islands With Total Value Divisible by K
Approach: Iterative DFS
Pattern : Grid Traversal / Connected Components

Time      : O(m * n)
Aux Space : O(m * n)

Key Insight:
Explore each positive connected component using a stack.
Accumulate its sum, mark visited cells as zero, and
count the island if its sum is divisible by k.
-------------------------------------------------------
*/

#include <vector>
#include <stack>
#include <utility>

using namespace std;

class Solution {
public:
    int countIslands(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();

        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        int count = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    continue;
                }

                long long total = grid[i][j];
                stack<pair<int, int>> st;

                st.push({i, j});
                grid[i][j] = 0;

                while (!st.empty()) {
                    auto [r, c] = st.top();
                    st.pop();

                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d];
                        int nc = c + dc[d];

                        if (nr >= 0 && nr < m &&
                            nc >= 0 && nc < n &&
                            grid[nr][nc] > 0) {

                            total += grid[nr][nc];

                            grid[nr][nc] = 0;
                            st.push({nr, nc});
                        }
                    }
                }

                if (total % k == 0) {
                    count++;
                }
            }
        }

        return count;
    }
};