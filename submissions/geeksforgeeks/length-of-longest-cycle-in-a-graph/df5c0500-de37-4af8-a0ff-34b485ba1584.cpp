#include <algorithm>
#include <vector>

using namespace std;

class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        vector<int> global_visited(n, 0);
        vector<int> cur_walk(n, -1);
        vector<int> step_idx(n, 0);

        int ans = -1;

        for (int start = 0; start < n; ++start) {
            if (global_visited[start]) continue;

            vector<int> path;
            int u = start;
            int step = 0;

            while (u != -1 && !global_visited[u]) {
                if (cur_walk[u] == start) {
                    ans = max(ans, step - step_idx[u]);
                    break;
                }
                if (cur_walk[u] != -1) {
                    break;
                }

                cur_walk[u] = start;
                step_idx[u] = step++;
                path.push_back(u);

                u = adj[u].empty() ? -1 : adj[u][0];
            }

            for (int node : path) {
                global_visited[node] = 1;
            }
        }

        return ans;
    }
};
