class Solution {
  public:
    bool isCyclic(vector<vector<int>> &adj) {
        int V = static_cast<int>(adj.size());
        vector<int> indegree(V, 0);

        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                ++indegree[v];
            }
        }

        queue<int> q;
        for (int i = 0; i < V; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        int processed = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++processed;

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return processed != V;
    }
};