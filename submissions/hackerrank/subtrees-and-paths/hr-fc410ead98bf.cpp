#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll NEG_INF = LLONG_MIN / 4;

class SegmentTree {
    int n;
    vector<ll> tree, lazy;

    void apply(int node, ll value) {
        tree[node] += value;
        lazy[node] += value;
    }

    void push(int node) {
        if (lazy[node] == 0) return;
        apply(node * 2, lazy[node]);
        apply(node * 2 + 1, lazy[node]);
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int ql, int qr, ll value) {
        if (qr <= l || r <= ql) return;

        if (ql <= l && r <= qr) {
            apply(node, value);
            return;
        }

        push(node);
        int mid = (l + r) / 2;

        update(node * 2, l, mid, ql, qr, value);
        update(node * 2 + 1, mid, r, ql, qr, value);

        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }

    ll query(int node, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return NEG_INF;
        if (ql <= l && r <= qr) return tree[node];

        push(node);
        int mid = (l + r) / 2;

        return max(
            query(node * 2, l, mid, ql, qr),
            query(node * 2 + 1, mid, r, ql, qr)
        );
    }

public:
    SegmentTree(int size) : n(size) {
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void update(int l, int r, ll value) {
        update(1, 0, n, l, r, value);
    }

    ll query(int l, int r) {
        return query(1, 0, n, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, -1), depth(n + 1, 0);
    vector<int> subtree(n + 1, 1), heavy(n + 1, -1);
    vector<int> order;
    order.reserve(n);

    vector<int> st = {1};
    parent[1] = 0;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);

        for (int v : adj[u]) {
            if (v == parent[u] || parent[v] != -1) continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }

    for (int i = n - 1; i > 0; i--) {
        int u = order[i];
        int p = parent[u];

        subtree[p] += subtree[u];

        if (heavy[p] == -1 || subtree[u] > subtree[heavy[p]])
            heavy[p] = u;
    }

    vector<int> head(n + 1), pos(n + 1);
    int timer = 0;

    vector<pair<int, int>> chains = {{1, 1}};

    while (!chains.empty()) {
        auto [start, chainHead] = chains.back();
        chains.pop_back();

        for (int u = start; u != -1; u = heavy[u]) {
            head[u] = chainHead;
            pos[u] = timer++;

            for (int v : adj[u]) {
                if (parent[v] == u && v != heavy[u])
                    chains.push_back({v, v});
            }
        }
    }

    SegmentTree seg(n);

    auto queryPath = [&](int u, int v) {
        ll answer = NEG_INF;

        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]])
                swap(u, v);

            answer = max(answer, seg.query(pos[head[u]], pos[u] + 1));
            u = parent[head[u]];
        }

        if (depth[u] > depth[v])
            swap(u, v);

        answer = max(answer, seg.query(pos[u], pos[v] + 1));
        return answer;
    };

    int q;
    cin >> q;

    while (q--) {
        string type;
        int u;
        cin >> type >> u;

        if (type == "add") {
            ll value;
            cin >> value;
            seg.update(pos[u], pos[u] + subtree[u], value);
        } else {
            int v;
            cin >> v;
            cout << queryPath(u, v) << '\n';
        }
    }

    return 0;
}
