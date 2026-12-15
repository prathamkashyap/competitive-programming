/*
-------------------------------------------------------
Problem 1466. Reorder Routes to Make All Paths Lead
to the City Zero

Approach : Depth-First Search
Pattern  : Graph, Tree, DFS, Edge Direction

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Treat every road as an undirected edge for traversal,
but store whether its original direction points away
from city 0.

For an original edge a -> b:
    graph[a].push_back({b, 1});
    graph[b].push_back({a, 0});

While traversing from city 0:
- cost 1 -> this road must be reversed
- cost 0 -> this road is already correct

Since the graph is a tree, every edge is processed once.

-------------------------------------------------------
*/

class Solution {
public:
    int dfs(int city, int parent, vector<vector<pair<int, int>>>& graph) {
        int changes = 0;

        for (auto [next, cost] : graph[city]) {
            if (next == parent)
                continue;

            changes += cost;
            changes += dfs(next, city, graph);
        }

        return changes;
    }

    int minReorder(int n, vector<vector<int>>& connections) {
        vector<vector<pair<int, int>>> graph(n);

        for (auto& connection : connections) {
            int a = connection[0];
            int b = connection[1];

            graph[a].push_back({b, 1});
            graph[b].push_back({a, 0});
        }

        return dfs(0, -1, graph);
    }
};