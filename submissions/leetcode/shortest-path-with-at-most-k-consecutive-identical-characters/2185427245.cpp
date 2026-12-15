/*
-------------------------------------------------------
Problem : 3970. Shortest Path With At Most K Consecutive
          Identical Characters
Approach: Dijkstra + State Expansion
Pattern : Graph / Shortest Path / Priority Queue

Time      : O((n + m) * k * log(n * k))
Aux Space : O(n * k + m * k)

Key Insight:
The state consists of (node, consecutiveCount).
Different consecutive counts at the same node must
be maintained separately because they allow different
future transitions.
-------------------------------------------------------
*/

#include <vector>
#include <string>
#include <queue>
#include <tuple>
#include <functional>
#include <limits>

using namespace std;

class Solution {
public:
    int shortestPath(int n, vector<vector<int>>& edges,
                     string labels, int k) {

        vector<vector<pair<int, int>>> adj(n);

        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];

            adj[u].push_back({v, w});
        }

        const long long INF = numeric_limits<long long>::max() / 4;

        vector<vector<long long>> dist(
            n, vector<long long>(k + 1, INF)
        );

        using State = tuple<long long, int, int>;

        priority_queue<State, vector<State>, greater<State>> pq;

        dist[0][1] = 0;
        pq.push({0, 0, 1});

        while (!pq.empty()) {
            auto [cost, u, count] = pq.top();
            pq.pop();

            if (cost != dist[u][count]) {
                continue;
            }

            if (u == n - 1) {
                return static_cast<int>(cost);
            }

            for (auto [v, w] : adj[u]) {
                int nextCount =
                    (labels[u] == labels[v]) ? count + 1 : 1;

                if (nextCount > k) {
                    continue;
                }

                long long newCost = cost + w;

                if (newCost < dist[v][nextCount]) {
                    dist[v][nextCount] = newCost;
                    pq.push({newCost, v, nextCount});
                }
            }
        }

        return -1;
    }
};