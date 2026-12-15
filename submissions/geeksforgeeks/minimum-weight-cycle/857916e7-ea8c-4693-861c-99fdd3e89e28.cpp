#include <algorithm>
#include <vector>

using namespace std;

class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int V = static_cast<int>(adj.size());
        const int INF = 1e8;

        vector<vector<int>> weight(V, vector<int>(V, INF));
        vector<vector<int>> dist(V, vector<int>(V, INF));
        int ans = INF;

        for (int i = 0; i < V; ++i) {
            weight[i][i] = 0;
            dist[i][i] = 0;
        }

        // Populate direct edge weights
        for (int u = 0; u < V; ++u) {
            for (const auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                if (u == v) {
                    ans = min(ans, w);
                } else {
                    if (weight[u][v] != INF) {
                        // Two parallel edges form a 2-cycle
                        ans = min(ans, weight[u][v] + w);
                    }
                    weight[u][v] = min(weight[u][v], w);
                    dist[u][v] = weight[u][v];
                }
            }
        }

        // Floyd-Warshall with cycle detection
        for (int k = 0; k < V; ++k) {
            // Check simple cycles where k is the highest-indexed vertex
            for (int i = 0; i < k; ++i) {
                if (weight[i][k] == INF) continue;
                for (int j = i + 1; j < k; ++j) {
                    if (weight[k][j] != INF && dist[i][j] != INF) {
                        ans = min(ans, dist[i][j] + weight[i][k] + weight[k][j]);
                    }
                }
            }

            // Standard shortest-path relaxation via k
            for (int i = 0; i < V; ++i) {
                if (dist[i][k] == INF) continue;
                for (int j = 0; j < V; ++j) {
                    if (dist[k][j] != INF) {
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    }
                }
            }
        }

        return ans;
    }
};
