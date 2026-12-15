#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        long long total = 0;

        // 1. Regular pyramids (apex at top, expanding downward)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (r + 1 < m && c - 1 >= 0 && c + 1 < n) {
                        dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    } else {
                        dp[r][c] = 1;
                    }
                    total += dp[r][c] - 1;
                }
            }
        }

        // 2. Inverse pyramids (apex at bottom, expanding upward)
        vector<vector<int>> inv(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (r - 1 >= 0 && c - 1 >= 0 && c + 1 < n) {
                        inv[r][c] = 1 + min({inv[r - 1][c - 1], inv[r - 1][c], inv[r - 1][c + 1]});
                    } else {
                        inv[r][c] = 1;
                    }
                    total += inv[r][c] - 1;
                }
            }
        }

        return static_cast<int>(total);
    }
};
