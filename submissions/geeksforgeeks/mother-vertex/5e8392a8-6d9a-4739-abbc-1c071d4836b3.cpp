class Solution {
public:
    int findMotherVertex(int V, vector<vector<int>>& edges) {
        vector<vector<int>> adj(V), revAdj(V);

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            revAdj[v].push_back(u);
        }

        vector<bool> visited(V, false);
        int candidate = -1;

        auto dfs = [&](int start, vector<vector<int>>& graph) {
            stack<int> st;
            st.push(start);
            visited[start] = true;

            int count = 0;

            while (!st.empty()) {
                int u = st.top();
                st.pop();
                count++;

                for (int v : graph[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        st.push(v);
                    }
                }
            }

            return count;
        };

        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                dfs(i, adj);
                candidate = i;
            }
        }

        fill(visited.begin(), visited.end(), false);

        if (dfs(candidate, adj) != V) {
            return -1;
        }

        fill(visited.begin(), visited.end(), false);

        stack<int> st;
        st.push(candidate);
        visited[candidate] = true;

        int ans = candidate;

        while (!st.empty()) {
            int u = st.top();
            st.pop();

            ans = min(ans, u);

            for (int v : revAdj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    st.push(v);
                }
            }
        }

        return ans;
    }
};