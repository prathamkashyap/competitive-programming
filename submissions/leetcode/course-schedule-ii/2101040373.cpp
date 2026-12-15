class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses, 0);

        for (auto& edge : prerequisites) {
            adj[edge[1]].push_back(edge[0]);
            indegree[edge[0]]++;
        }

        queue<int> q;

        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> order;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int neighbor : adj[node]) {
                indegree[neighbor]--;

                if (indegree[neighbor] == 0)
                    q.push(neighbor);
            }
        }

        if (order.size() != numCourses)
            return {};

        return order;
    }
};

/*

-------------------------------------------------------
Problem 210. Course Schedule II

Approach : Kahn's Algorithm (BFS Topological Sort)
Pattern  : Directed Graph, Topological Sort

Time      : O(V + E)
Aux Space : O(V + E)
Output    : O(V)

Key Insight:
Build a directed graph where each prerequisite points
to the course that depends on it. Start with courses
having indegree 0 and repeatedly remove them. The order
in which courses are removed is the required topological
ordering. If fewer than V courses are processed, a
cycle exists and no valid ordering is possible.

-------------------------------------------------------

*/