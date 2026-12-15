#include <vector>
#include <queue>
#include <utility>
#include <functional>

using namespace std;

class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = static_cast<int>(adj.size());
        if (V == 0) {
            return 0;
        }

        // Min-heap of {edge_weight, vertex}
        using P = pair<int, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        vector<bool> visited(V, false);

        pq.push({0, 0});
        int mst_weight = 0;
        int visited_count = 0;

        while (!pq.empty() && visited_count < V) {
            auto [w, u] = pq.top();
            pq.pop();

            if (visited[u]) {
                continue;
            }

            visited[u] = true;
            mst_weight += w;
            ++visited_count;

            for (const auto &edge : adj[u]) {
                int v = edge[0];
                int edge_w = edge[1];
                if (!visited[v]) {
                    pq.push({edge_w, v});
                }
            }
        }

        return mst_weight;
    }
};