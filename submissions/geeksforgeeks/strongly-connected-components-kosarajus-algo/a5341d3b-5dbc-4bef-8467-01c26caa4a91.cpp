#include <vector>
#include <utility>

using namespace std;

class Solution {
  public:
    int countSCC(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<int> vis(V, 0);
        vector<int> order;
        order.reserve(V);

        // Step 1: Compute vertices in order of completion time (iterative DFS)
        for (int i = 0; i < V; ++i) {
            if (vis[i]) continue;

            vector<pair<int, int>> st;
            st.emplace_back(i, 0);
            vis[i] = 1;

            while (!st.empty()) {
                auto& [u, idx] = st.back();
                if (idx < static_cast<int>(adj[u].size())) {
                    int v = adj[u][idx++];
                    if (!vis[v]) {
                        vis[v] = 1;
                        st.emplace_back(v, 0);
                    }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }

        // Step 2: Build the transposed (reversed) graph
        vector<vector<int>> rev_adj(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                rev_adj[v].push_back(u);
            }
        }

        // Step 3: Process vertices in reverse finishing order on the transposed graph
        fill(vis.begin(), vis.end(), 0);
        int scc_count = 0;
        vector<int> dfs_stack;

        for (int i = V - 1; i >= 0; --i) {
            int start = order[i];
            if (vis[start]) continue;

            ++scc_count;
            vis[start] = 1;
            dfs_stack.push_back(start);

            while (!dfs_stack.empty()) {
                int u = dfs_stack.back();
                dfs_stack.pop_back();

                for (int v : rev_adj[u]) {
                    if (!vis[v]) {
                        vis[v] = 1;
                        dfs_stack.push_back(v);
                    }
                }
            }
        }

        return scc_count;
    }
};
