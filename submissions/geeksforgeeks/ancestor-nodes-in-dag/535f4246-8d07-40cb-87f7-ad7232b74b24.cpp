#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<vector<int>> ancestors(V);
        vector<int> vis(V, -1);

        auto dfs = [&](auto& self, int ancestor, int curr) -> void {
            for (int next : adj[curr]) {
                if (vis[next] != ancestor) {
                    vis[next] = ancestor;
                    ancestors[next].push_back(ancestor);
                    self(self, ancestor, next);
                }
            }
        };

        for (int u = 0; u < V; ++u) {
            vis[u] = u;
            dfs(dfs, u, u);
        }

        return ancestors;
    }
};
