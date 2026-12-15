#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdio>

using namespace std;

using ll = long long;
const ll INF = (1LL << 62);

struct Edge {
    int to;
    ll weight;
};

struct Node {
    ll da, db;

    bool operator<(const Node& other) const {
        if (da != other.da) {
            return da < other.da;
        }
        return db < other.db;
    }
};

vector<ll> dijkstra(int source, const vector<vector<Edge>>& graph) {
    int n = static_cast<int>(graph.size());
    vector<ll> dist(n, INF);

    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u]) {
            continue;
        }

        for (const Edge& e : graph[u]) {
            ll nd = d + e.weight;

            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                pq.push({nd, e.to});
            }
        }
    }

    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, M, K;
        cin >> N >> M >> K;

        vector<vector<Edge>> graph(N + 1);

        int A = 0, B = 0;
        ll C = 0;

        for (int i = 1; i <= M; ++i) {
            int u, v;
            ll w;
            cin >> u >> v >> w;

            graph[u].push_back({v, w});
            graph[v].push_back({u, w});

            if (i == K) {
                A = u;
                B = v;
                C = w;
            }
        }

        vector<ll> distA = dijkstra(A, graph);
        vector<ll> distB = dijkstra(B, graph);

        vector<Node> nodes;
        nodes.reserve(N);

        for (int i = 1; i <= N; ++i) {
            nodes.push_back({distA[i], distB[i]});
        }

        sort(nodes.begin(), nodes.end());

        ll bestRadius2 = 2 * nodes.back().da;
        ll bestPosition2 = 0;

        int p = N - 1;

        for (int i = N - 2; i >= 0; --i) {
            if (nodes[i].db > nodes[p].db) {
                ll candidateRadius2 =
                    nodes[i].da + nodes[p].db + C;

                if (candidateRadius2 < bestRadius2) {
                    bestRadius2 = candidateRadius2;
                    bestPosition2 =
                        nodes[p].db + C - nodes[i].da;
                }

                p = i;
            }
        }

        ll candidateRadius2 = 2 * nodes[p].db;

        if (candidateRadius2 < bestRadius2) {
            bestRadius2 = candidateRadius2;
            bestPosition2 = 2 * C;
        }

        printf("%.5f %.5f\n",
               bestPosition2 / 2.0,
               bestRadius2 / 2.0);
    }

    return 0;
}
