class Solution {
public:
    vector<int> largestSquare(vector<vector<int>>& mat, vector<vector<int>>& queries, int k) {
        int n = mat.size();
        int m = mat[0].size();

        vector<vector<int>> prefix(n + 1, vector<int>(m + 1, 0));

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                prefix[i][j] = mat[i - 1][j - 1]
                             + prefix[i - 1][j]
                             + prefix[i][j - 1]
                             - prefix[i - 1][j - 1];
            }
        }

        auto getSum = [&](int r1, int c1, int r2, int c2) {
            return prefix[r2 + 1][c2 + 1]
                 - prefix[r1][c2 + 1]
                 - prefix[r2 + 1][c1]
                 + prefix[r1][c1];
        };

        vector<int> ans;
        ans.reserve(queries.size());

        for (auto &q : queries) {
            int r = q[0];
            int c = q[1];

            if (mat[r][c] > k) {
                ans.push_back(-1);
                continue;
            }

            int low = 0;
            int high = min({r, c, n - 1 - r, m - 1 - c});
            int best = 0;

            while (low <= high) {
                int mid = low + (high - low) / 2;

                int r1 = r - mid;
                int c1 = c - mid;
                int r2 = r + mid;
                int c2 = c + mid;

                if (getSum(r1, c1, r2, c2) <= k) {
                    best = mid;
                    low = mid + 1;
                } else {
                    high = mid - 1;
                }
            }

            ans.push_back(2 * best + 1);
        }

        return ans;
    }
};