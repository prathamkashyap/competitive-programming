class Solution {
  public:
    bool isCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);

        for (int start = 0; start < V; start++) {
            if (visited[start]) continue;

            queue<pair<int, int>> q;
            visited[start] = true;
            q.push({start, -1});

            while (!q.empty()) {
                int u = q.front().first;
                int parent = q.front().second;
                q.pop();

                for (int v : adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push({v, u});
                    } else if (v != parent) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
};