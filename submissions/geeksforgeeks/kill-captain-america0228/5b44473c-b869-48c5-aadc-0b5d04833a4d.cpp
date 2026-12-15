#include <queue>
#include <vector>

using namespace std;

class Solution {
  private:
    int bfsCount(int start, const vector<vector<int>>& graph, vector<int>& vis) {
        queue<int> q;
        q.push(start);
        vis[start] = 1;
        int count = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++count;

            for (int v : graph[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
        return count;
    }

  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        if (n <= 0) {
            return 0;
        }

        vector<vector<int>> adj(n + 1), rev_adj(n + 1);
        for (const auto& edge : gates) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            rev_adj[v].push_back(u);
        }

        // Step 1: Find candidate mother vertex in the reversed graph
        vector<int> vis(n + 1, 0);
        int cand = 1;
        for (int i = 1; i <= n; ++i) {
            if (!vis[i]) {
                bfsCount(i, rev_adj, vis);
                cand = i;
            }
        }

        // Step 2: Verify that cand is reachable from all n rooms
        fill(vis.begin(), vis.end(), 0);
        if (bfsCount(cand, rev_adj, vis) < n) {
            return 0;
        }

        // Step 3: Count all rooms reachable from cand in the original graph (its sink SCC)
        fill(vis.begin(), vis.end(), 0);
        return bfsCount(cand, adj, vis);
    }
};
