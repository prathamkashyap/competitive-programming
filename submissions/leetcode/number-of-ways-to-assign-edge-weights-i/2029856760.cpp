class Solution {
public:
    static constexpr long long MOD = 1'000'000'007;

    long long power(long long base, long long exponent) {
        long long result = 1;

        while (exponent > 0) {
            if (exponent & 1) {
                result = (result * base) % MOD;
            }

            base = (base * base) % MOD;
            exponent >>= 1;
        }

        return result;
    }

    int assignEdgeWeights(vector<vector<int>>& edges) {
        int n = edges.size() + 1;

        vector<vector<int>> graph(n + 1);

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        queue<int> bfsQueue;
        bfsQueue.push(1);

        vector<bool> visited(n + 1, false);
        visited[1] = true;

        int maxDepth = -1;

        while (!bfsQueue.empty()) {
            int levelSize = bfsQueue.size();
            maxDepth++;

            while (levelSize--) {
                int node = bfsQueue.front();
                bfsQueue.pop();

                for (int nextNode : graph[node]) {
                    if (visited[nextNode]) continue;

                    visited[nextNode] = true;
                    bfsQueue.push(nextNode);
                }
            }
        }

        return power(2, maxDepth - 1);
    }
};