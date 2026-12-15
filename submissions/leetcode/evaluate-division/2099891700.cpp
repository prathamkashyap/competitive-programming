class Solution {
public:
    double dfs(string current, string target, unordered_map<string, vector<pair<string, double>>>& graph, unordered_set<string>& visited) {
        if (current == target) {
            return 1.0;
        }

        visited.insert(current);

        for (auto& [next, value] : graph[current]) {
            if (visited.count(next))
                continue;

            double result = dfs(next, target, graph, visited);

            if (result != -1.0)
                return value * result;
        }

        return -1.0;
    }
    
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        unordered_map<string, vector<pair<string, double>>> graph;

        for (int i=0; i<equations.size(); i++) {
            string a = equations[i][0];
            string b = equations[i][1];
            double value = values[i];

            graph[a].push_back({b, value});
            graph[b].push_back({a, 1.0/value});
        }

        vector<double> ans;

        for (auto& query : queries) {
            string start = query[0];
            string target = query[1];

            if (!graph.count(start) || !graph.count(target)) {
                ans.push_back(-1.0);
                continue;
            }

            unordered_set<string> visited;
            ans.push_back(dfs(start, target, graph, visited));
        }

        return ans;
    }
};

/*

-------------------------------------------------------
Problem 399. Evaluate Division

Approach : Graph + DFS
Pattern  : Graph Traversal, Weighted Graph

Time      : O((V + E) × Q)
Aux Space : O(V + E)

Key Insight:
Represent each equation a / b = k as two directed
weighted edges: a -> b with weight k and b -> a with
weight 1/k. For each query, DFS from the numerator to
the denominator, multiplying edge weights along the
path. If no path exists, return -1.0.

-------------------------------------------------------

*/