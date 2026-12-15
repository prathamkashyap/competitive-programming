/*

-------------------------------------------------------
Problem 3310. Remove Methods From Project

Approach : DFS
Pattern  : Graph Traversal

Time      : O(n + m)
Aux Space : O(n + m)
Output    : O(n)

Key Insight:
Treat methods as graph nodes and invocations as directed
edges. Starting from the buggy method, perform a DFS to
mark all suspicious methods. If any non-suspicious
method invokes a suspicious one, removing the
suspicious methods would break the project, so return
all methods. Otherwise, remove every suspicious method
and return the remaining ones.

-------------------------------------------------------

*/

class Solution {
public:
    void dfs(int node, vector<vector<int>>& graph, vector<bool>& vis) {
        vis[node] = true;

        for (int nei : graph[node]) {
            if (!vis[nei])
                dfs(nei, graph, vis);
        }
    }

    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> graph(n);

        for (auto& e : invocations)
            graph[e[0]].push_back(e[1]);

        vector<bool> suspicious(n, false);
        dfs(k, graph, suspicious);

        // If a non-suspicious method invokes a suspicious one,
        // nothing can be removed.
        for (auto& e : invocations) {
            if (!suspicious[e[0]] && suspicious[e[1]]) {
                vector<int> ans;
                for (int i = 0; i < n; i++)
                    ans.push_back(i);
                return ans;
            }
        }

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (!suspicious[i])
                ans.push_back(i);
        }

        return ans;
    }
};