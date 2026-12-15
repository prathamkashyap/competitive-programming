#include <algorithm>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

class Solution {
    pair<int, int> bfsFarthest(int start, int V, const vector<vector<int>>& adj) {
        vector<int> dist(V, -1);
        queue<int> q;

        dist[start] = 0;
        q.push(start);

        int farthest_node = start;
        int max_dist = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (dist[u] > max_dist) {
                max_dist = dist[u];
                farthest_node = u;
            }

            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }

        return {farthest_node, max_dist};
    }

  public:
    int diameter(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        if (V <= 1) {
            return 0;
        }

        auto [end_a, _] = bfsFarthest(0, V, adj);
        auto [end_b, diam] = bfsFarthest(end_a, V, adj);
        return diam;
    }
};
