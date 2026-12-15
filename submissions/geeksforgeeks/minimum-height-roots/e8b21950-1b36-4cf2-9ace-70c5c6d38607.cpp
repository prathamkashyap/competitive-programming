#include <queue>
#include <vector>

using namespace std;

class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        if (V <= 2) {
            vector<int> res;
            res.reserve(V);
            for (int i = 0; i < V; ++i) {
                res.push_back(i);
            }
            return res;
        }

        vector<int> deg(V, 0);
        queue<int> q;
        for (int u = 0; u < V; ++u) {
            deg[u] = static_cast<int>(adj[u].size());
            if (deg[u] == 1) {
                q.push(u);
            }
        }

        int remaining = V;
        while (remaining > 2) {
            int layer_size = static_cast<int>(q.size());
            remaining -= layer_size;

            for (int i = 0; i < layer_size; ++i) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    --deg[v];
                    if (deg[v] == 1) {
                        q.push(v);
                    }
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }
};
