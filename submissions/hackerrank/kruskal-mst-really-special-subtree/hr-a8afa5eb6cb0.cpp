#include <bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, sz;

public:
    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }
};

int kruskals(int g_nodes, vector<int> g_from, vector<int> g_to, vector<int> g_weight) {
    int m = g_weight.size();

    vector<array<int, 4>> edges;

    for (int i = 0; i < m; i++) {
        int u = g_from[i];
        int v = g_to[i];
        int w = g_weight[i];

        edges.push_back({w, u + v + w, u, v});
    }

    sort(edges.begin(), edges.end());

    DSU dsu(g_nodes);

    int mstWeight = 0;
    int count = 0;

    for (auto [w, sum, u, v] : edges) {
        if (dsu.unite(u, v)) {
            mstWeight += w;
            count++;

            if (count == g_nodes - 1)
                break;
        }
    }

    return mstWeight;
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

    int res = kruskals(g_nodes, g_from, g_to, g_weight);

    cout << res << '\n';

    return 0;
}
