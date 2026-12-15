class Solution {
public:
    bool solve(int node, vector<vector<int>>& adj, int m,
               vector<int>& color) {
        int V = adj.size();

        if (node == V)
            return true;

        for (int c = 1; c <= m; c++) {
            bool ok = true;

            for (int v : adj[node]) {
                if (color[v] == c) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                color[node] = c;

                if (solve(node + 1, adj, m, color))
                    return true;

                color[node] = 0;
            }
        }

        return false;
    }

    bool graphColoring(vector<vector<int>>& adj, int m) {
        int V = adj.size();
        vector<int> color(V, 0);

        return solve(0, adj, m, color);
    }
};