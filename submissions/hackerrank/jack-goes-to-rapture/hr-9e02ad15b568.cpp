#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll getCost(int g_nodes, vector<int> g_from, vector<int> g_to, vector<int> g_weight) {
    vector<vector<pair<int, int>>> adj(g_nodes + 1);

    for (int i = 0; i < (int)g_from.size(); i++) {
        int u = g_from[i];
        int v = g_to[i];
        int w = g_weight[i];

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    const ll INF = LLONG_MAX;

    vector<ll> dist(g_nodes + 1, INF);

    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [cost, u] = pq.top();
        pq.pop();

        if (cost != dist[u]) {
            continue;
        }

        if (u == g_nodes) {
            return cost;
        }

        for (auto [v, w] : adj[u]) {
            ll newCost = max(cost, (ll)w);

            if (newCost < dist[v]) {
                dist[v] = newCost;
                pq.push({newCost, v});
            }
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int g_nodes, g_edges;
    cin >> g_nodes >> g_edges;

    vector<int> g_from(g_edges);
    vector<int> g_to(g_edges);
    vector<int> g_weight(g_edges);

    for (int i = 0; i < g_edges; i++) {
        cin >> g_from[i] >> g_to[i] >> g_weight[i];
    }

    ll result = getCost(g_nodes, g_from, g_to, g_weight);

    if (result == -1) {
        cout << "NO PATH EXISTS\n";
    } else {
        cout << result << '\n';
    }

    return 0;
}
