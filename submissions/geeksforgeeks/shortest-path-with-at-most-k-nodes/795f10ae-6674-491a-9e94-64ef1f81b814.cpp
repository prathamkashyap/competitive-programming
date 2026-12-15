class Solution {
  public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        const int INF = 1e9;
        vector<int> dist(V, INF);
        dist[src] = 0;

        // At most k intermediate nodes means at most k + 1 edges
        for (int i = 0; i <= k; ++i) {
            vector<int> temp = dist;
            for (const auto& edge : edges) {
                int u = edge[0];
                int v = edge[1];
                int w = edge[2];

                if (dist[u] != INF && dist[u] + w < temp[v]) {
                    temp[v] = dist[u] + w;
                }
            }
            dist = move(temp);
        }

        return dist[dst] == INF ? -1 : dist[dst];
    }
};
