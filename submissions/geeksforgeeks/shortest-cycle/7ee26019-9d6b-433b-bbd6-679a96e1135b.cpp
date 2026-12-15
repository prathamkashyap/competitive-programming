#include <algorithm>
#include <limits>
#include <queue>
#include <vector>

using namespace std;

class Solution {
  public:
    int shortCycle(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        int ans = numeric_limits<int>::max();

        for (int start = 0; start < V; ++start) {
            vector<int> dist(V, -1);
            vector<int> parent(V, -1);
            queue<int> q;

            dist[start] = 0;
            q.push(start);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        q.push(v);
                    } else if (v != parent[u]) {
                        ans = min(ans, dist[u] + dist[v] + 1);
                    }
                }
            }
        }

        return (ans == numeric_limits<int>::max()) ? -1 : ans;
    }
};
