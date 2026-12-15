#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDegree, inDegree;

        // Reserve capacity to reduce hash table collisions and rehashing
        adj.reserve(pairs.size());
        outDegree.reserve(pairs.size());
        inDegree.reserve(pairs.size());

        // 1. Build the directed graph and compute node degrees
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        // 2. Find the starting node of the Eulerian path
        int startNode = pairs[0][0];
        for (const auto& [node, out] : outDegree) {
            if (out - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<vector<int>> result;
        result.reserve(pairs.size());

        // 3. Traverse edges via post-order DFS (Hierholzer's algorithm)
        auto dfs = [&](auto& self, int u) -> void {
            auto& neighbors = adj[u];
            while (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                self(self, v);
                result.push_back({u, v});
            }
        };

        dfs(dfs, startNode);

        // Post-order records edges in reverse; reverse to get the valid arrangement
        reverse(result.begin(), result.end());
        return result;
    }
};
