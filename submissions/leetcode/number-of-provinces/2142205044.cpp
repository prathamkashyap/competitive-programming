/*
-------------------------------------------------------
Problem 547. Number of Provinces

Approach : Depth-First Search
Pattern  : Graph, Connected Components, DFS

Time      : O(n^2)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Treat each city as a graph node and the given matrix as
an adjacency matrix.

For every unvisited city, start a DFS and mark every
city belonging to the same connected component as
visited.

Each new DFS represents one province.

-------------------------------------------------------
*/

class Solution {
public:
    void dfs(int city, vector<vector<int>>& isConnected, vector<bool>& visited) {
        visited[city] = true;

        for (int i = 0; i < isConnected.size(); i++) {
            if (isConnected[city][i] && !visited[i])
                dfs(i, isConnected, visited);
        }
    }

    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();

        vector<bool> visited(n, false);
        int provinces = 0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, isConnected, visited);
                provinces++;
            }
        }

        return provinces;
    }
};