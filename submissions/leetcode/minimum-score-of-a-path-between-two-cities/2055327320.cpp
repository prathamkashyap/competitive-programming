// Incorrect Logic [NO GRAPH]
// class Solution {
// public:
//     int minScore(int n, vector<vector<int>>& roads) {

//         int size = roads.size();
//         int minimum = INT_MAX;

//         for (int i=0; i<size; i++) {
//             minimum = min(roads[i][2], minimum);
//         }
//         return minimum;
//     }
// };


/* // DFS Solution
class Solution {
public:
    int ans = INT_MAX;

    void dfs(int node, vector<vector<pair<int, int>>> &adj, vector<bool> &visited) {
        visited[node] = true;

        for (auto &it : adj[node]) {
            int next = it.first;
            int wt = it.second;

            ans = min(ans, wt);

            if (!visited[next]) {
                dfs(next, adj, visited);
            }
        }
    }

    int minScore(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n+1);

        for (auto &road : roads) {
            int u = road[0];
            int v = road[1];
            int w = road[2];

            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        vector<bool> visited(n+1, false);
        dfs(1, adj, visited);
        return ans;
    }
};
*/


/* BFS Solution */
class Solution {
public: 
    int minScore(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int, int>>> adj(n+1);

        for (auto &road : roads) {
            adj[road[0]].push_back({road[1], road[2]});
            adj[road[1]].push_back({road[0], road[2]});
        }

        vector<bool> visited(n+1, false);
        queue<int> q;

        q.push(1);
        visited[1] = true;

        int ans = INT_MAX;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            for (auto &it : adj[node]) {
                int next = it.first;
                int wt = it.second;

                ans = min(ans, wt);

                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
        return ans;
    }
};