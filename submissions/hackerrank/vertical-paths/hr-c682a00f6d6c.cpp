#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct MinCostFlow {
    struct Edge {
        int to, rev, cap;
        ll cost;
    };

    int n;
    vector<vector<Edge>> graph;

    MinCostFlow(int n) : n(n), graph(n) {}

    void addEdge(int u, int v, int cap, ll cost) {
        Edge a = {v, (int)graph[v].size(), cap, cost};
        Edge b = {u, (int)graph[u].size(), 0, -cost};

        graph[u].push_back(a);
        graph[v].push_back(b);
    }

    ll solve(int source, int sink, int required) {
        const ll INF = LLONG_MAX / 4;

        vector<ll> potential(n, 0), dist(n);
        vector<int> parent(n), edgeIndex(n);

        ll totalCost = 0;
        int totalFlow = 0;

        while (totalFlow < required) {
            fill(dist.begin(), dist.end(), INF);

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

                if (d != dist[u]) continue;

                for (int i = 0; i < (int)graph[u].size(); i++) {
                    const Edge& e = graph[u][i];

                    if (e.cap <= 0) continue;

                    ll nd = d + e.cost
                          + potential[u] - potential[e.to];

                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        parent[e.to] = u;
                        edgeIndex[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }

            if (dist[sink] == INF) break;

            for (int i = 0; i < n; i++) {
                if (dist[i] != INF) {
                    potential[i] += dist[i];
                }
            }

            int flow = required - totalFlow;

            for (int v = sink; v != source; v = parent[v]) {
                flow = min(
                    flow,
                    graph[parent[v]][edgeIndex[v]].cap
                );
            }

            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                int id = edgeIndex[v];

                Edge& e = graph[u][id];

                totalCost += 1LL * flow * e.cost;

                e.cap -= flow;
                graph[v][e.rev].cap += flow;
            }

            totalFlow += flow;
        }

        return totalCost;
    }
};

ll verticalPaths(int n, vector<vector<int>>& paths,
                 vector<vector<int>>& edges) {
    vector<vector<pair<int, int>>> tree(n + 1);

    for (auto& e : edges) {
        int u = e[0];
        int v = e[1];
        int d = e[2];

        tree[u].push_back({v, d});
        tree[v].push_back({u, d});
    }

    int source = n + 1;
    int sink = n + 2;

    MinCostFlow mcf(n + 3);

    vector<int> parent(n + 1, -1);
    vector<int> balance(n + 1, 0);

    vector<int> order;
    order.reserve(n);
    order.push_back(1);

    parent[1] = 0;

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (auto [v, d] : tree[u]) {
            if (v == parent[u]) continue;

            parent[v] = u;
            order.push_back(v);

            mcf.addEdge(u, v, d, 0);
        }
    }

    ll totalCost = 0;

    for (auto& p : paths) {
        int u = p[0];
        int v = p[1];
        ll c = p[2];

        totalCost += c;

        balance[u]++;
        balance[v]--;

        mcf.addEdge(u, v, 1, c);
    }

    int requiredFlow = 0;

    for (int i = 1; i <= n; i++) {
        if (balance[i] > 0) {
            mcf.addEdge(source, i, balance[i], 0);
            requiredFlow += balance[i];
        } else if (balance[i] < 0) {
            mcf.addEdge(i, sink, -balance[i], 0);
        }
    }

    ll minimumRemovedCost = mcf.solve(
        source, sink, requiredFlow
    );

    return totalCost - minimumRemovedCost;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<vector<int>> edges(n - 1, vector<int>(3));

        for (int i = 0; i < n - 1; i++) {
            cin >> edges[i][0]
                >> edges[i][1]
                >> edges[i][2];
        }

        vector<vector<int>> paths(m, vector<int>(3));

        for (int i = 0; i < m; i++) {
            cin >> paths[i][0]
                >> paths[i][1]
                >> paths[i][2];
        }

        cout << verticalPaths(n, paths, edges) << '\n';
    }

    return 0;
}
