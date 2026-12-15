class Solution {
    bool canReach(int r, int c, vector<vector<int>>& mat,
                  vector<vector<int>>& memo) {
        int n = mat.size();

        if (r >= n || c >= n || mat[r][c] == 0)
            return false;

        if (r == n - 1 && c == n - 1)
            return true;

        if (memo[r][c] != -1)
            return memo[r][c];

        for (int jump = 1; jump <= mat[r][c]; jump++) {
            // Prefer moving right first.
            if (c + jump < n &&
                canReach(r, c + jump, mat, memo))
                return memo[r][c] = 1;

            // Then try moving down.
            if (r + jump < n &&
                canReach(r + jump, c, mat, memo))
                return memo[r][c] = 1;
        }

        return memo[r][c] = 0;
    }

public:
    vector<vector<int>> shortestDist(vector<vector<int>>& mat) {
        int n = mat.size();

        vector<vector<int>> memo(n, vector<int>(n, -1));
        vector<vector<int>> path(n, vector<int>(n, 0));

        if (!canReach(0, 0, mat, memo))
            return {{-1}};

        int r = 0, c = 0;
        path[r][c] = 1;

        while (r != n - 1 || c != n - 1) {
            bool moved = false;

            for (int jump = 1; jump <= mat[r][c]; jump++) {
                // Right before down for equal jump lengths.
                if (c + jump < n &&
                    canReach(r, c + jump, mat, memo)) {
                    c += jump;
                    path[r][c] = 1;
                    moved = true;
                    break;
                }

                if (r + jump < n &&
                    canReach(r + jump, c, mat, memo)) {
                    r += jump;
                    path[r][c] = 1;
                    moved = true;
                    break;
                }
            }

            if (!moved)
                return {{-1}};
        }

        return path;
    }
};