#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = LLONG_MAX / 4;

struct Edge {
    int u, v;
    ll w;
};

struct SegmentTree {
    int n;
    vector<ll> tree;

    SegmentTree(int n) : n(n), tree(4 * max(1, n), INF) {}

    void update(int node, int l, int r, int ql, int qr, ll val) {
        if (ql > r || qr < l || ql > qr)
            return;

        if (ql <= l && r <= qr) {
            tree[node] = min(tree[node], val);
            return;
        }

        int mid = (l + r) / 2;

        update(node * 2, l, mid, ql, qr, val);
        update(node * 2 + 1, mid + 1, r, ql, qr, val);
    }

    void update(int l, int r, ll val) {
        if (n > 0 && l <= r)
            update(1, 0, n - 1, l, r, val);
    }

    ll query(int node, int l, int r, int pos) {
        if (l == r)
            return tree[node];

        int mid = (l + r) / 2;

        if (pos <= mid)
            return min(tree[node], query(node * 2, l, mid, pos));

        return min(tree[node], query(node * 2 + 1, mid + 1, r, pos));
    }

    ll query(int pos) {
        return query(1, 0, n - 1, pos);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    vector<vector<pair<int, int>>> adj(n);

    auto key = [&](int u, int v) -> ll {
        if (u > v)
            swap(u, v);

        return 1LL * u * n + v;
    };

    unordered_map<ll, int> edgeId;
    edgeId.reserve(2 * m);

    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;

        edges[i] = {u, v, w};

        adj[u].push_back({v, i});
        adj[v].push_back({u, i});

        edgeId[key(u, v)] = i;
    }

    int s, d;
    cin >> s >> d;

    auto dijkstra = [&](int start, vector<int>& parent,
                        vector<int>& parentEdge) {
        vector<ll> dist(n, INF);

        parent.assign(n, -1);
        parentEdge.assign(n, -1);

        priority_queue<pair<ll, int>,
                       vector<pair<ll, int>>,
                       greater<pair<ll, int>>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();

            if (du != dist[u])
                continue;

            for (auto [v, id] : adj[u]) {
                ll nd = du + edges[id].w;

                if (nd < dist[v]) {
                    dist[v] = nd;
                    parent[v] = u;
                    parentEdge[v] = id;

                    pq.push({nd, v});
                }
            }
        }

        return dist;
    };

    vector<int> parentS, parentEdgeS;
    vector<int> parentD, parentEdgeD;

    vector<ll> distS = dijkstra(s, parentS, parentEdgeS);
    vector<ll> distD = dijkstra(d, parentD, parentEdgeD);

    int q;
    cin >> q;

    if (distS[d] == INF || s == d) {
        while (q--) {
            int u, v;
            cin >> u >> v;

            if (s == d)
                cout << "0\n";
            else
                cout << "Infinity\n";
        }

        return 0;
    }

    vector<int> path;

    for (int u = d; u != -1; u = parentS[u])
        path.push_back(u);

    reverse(path.begin(), path.end());

    int k = (int)path.size() - 1;

    vector<int> position(n, -1);
    vector<int> pathEdge(m, -1);

    for (int i = 0; i <= k; i++)
        position[path[i]] = i;

    for (int i = 0; i < k; i++) {
        int id = parentEdgeS[path[i + 1]];

        pathEdge[id] = i;
        parentD[path[i]] = path[i + 1];
    }

    parentD[d] = -1;

    vector<vector<int>> childrenS(n), childrenD(n);

    for (int i = 0; i < n; i++) {
        if (parentS[i] != -1)
            childrenS[parentS[i]].push_back(i);

        if (parentD[i] != -1)
            childrenD[parentD[i]].push_back(i);
    }

    vector<int> left(n, -1), right(n, -1);

    auto assignLabels = [&](int root,
                            vector<vector<int>>& children,
                            vector<int>& label) {
        vector<int> st = {root};

        label[root] = position[root];

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();

            for (int v : children[u]) {
                if (position[v] != -1)
                    label[v] = position[v];
                else
                    label[v] = label[u];

                st.push_back(v);
            }
        }
    };

    assignLabels(s, childrenS, left);
    assignLabels(d, childrenD, right);

    SegmentTree seg(k);

    auto process = [&](int u, int v, ll w) {
        if (left[u] == -1 || right[v] == -1)
            return;

        if (distS[u] == INF || distD[v] == INF)
            return;

        if (left[u] < right[v]) {
            ll candidate = distS[u] + w + distD[v];

            seg.update(left[u], right[v] - 1, candidate);
        }
    };

    for (int i = 0; i < m; i++) {
        if (pathEdge[i] != -1)
            continue;

        auto [u, v, w] = edges[i];

        process(u, v, w);
        process(v, u, w);
    }

    vector<ll> replacement(k);

    for (int i = 0; i < k; i++)
        replacement[i] = seg.query(i);

    while (q--) {
        int u, v;
        cin >> u >> v;

        auto it = edgeId.find(key(u, v));

        if (it == edgeId.end() || pathEdge[it->second] == -1) {
            cout << distS[d] << '\n';
            continue;
        }

        ll ans = replacement[pathEdge[it->second]];

        if (ans == INF)
            cout << "Infinity\n";
        else
            cout << ans << '\n';
    }

    return 0;
}
