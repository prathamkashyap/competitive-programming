class Solution {
public:
    int minEdges(vector<vector<int>>& adj, int u, int v) {
        vector<int> dist(adj.size(), -1);
        queue<int> q;

        q.push(u);
        dist[u] = 0;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            if (node == v)
                return dist[node];

            for (int neighbor : adj[node]) {
                if (dist[neighbor] == -1) {
                    dist[neighbor] = dist[node] + 1;
                    q.push(neighbor);
                }
            }
        }

        return -1;
    }
};