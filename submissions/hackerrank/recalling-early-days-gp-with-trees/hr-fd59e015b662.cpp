#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

using ll = long long;
const ll MOD = 100711433LL;

ll norm(ll x) {
    x %= MOD;
    if (x < 0)
        x += MOD;
    return x;
}

class SegmentTree {
    int n;
    const vector<ll>& powers;
    const vector<ll>& geom;
    vector<ll> sum, lazyForward, lazyBackward;

    void applyForward(int p, int l, int r, ll a) {
        sum[p] = (sum[p] + a * geom[r - l]) % MOD;
        lazyForward[p] = (lazyForward[p] + a) % MOD;
    }

    void applyBackward(int p, int l, int r, ll a) {
        sum[p] = (sum[p] + a * geom[r - l]) % MOD;
        lazyBackward[p] = (lazyBackward[p] + a) % MOD;
    }

    void push(int p, int l, int r) {
        if (r - l <= 1)
            return;

        int mid = (l + r) / 2;

        if (lazyForward[p] != 0) {
            ll a = lazyForward[p];

            applyForward(p * 2, l, mid, a);
            applyForward(
                p * 2 + 1, mid, r,
                a * powers[mid - l] % MOD
            );

            lazyForward[p] = 0;
        }

        if (lazyBackward[p] != 0) {
            ll a = lazyBackward[p];

            applyBackward(p * 2 + 1, mid, r, a);
            applyBackward(
                p * 2, l, mid,
                a * powers[r - mid] % MOD
            );

            lazyBackward[p] = 0;
        }
    }

    void addForward(int p, int l, int r,
                    int ql, int qr, ll first) {
        if (qr <= l || r <= ql)
            return;

        if (ql <= l && r <= qr) {
            ll a = first * powers[l - ql] % MOD;
            applyForward(p, l, r, a);
            return;
        }

        push(p, l, r);

        int mid = (l + r) / 2;

        addForward(p * 2, l, mid, ql, qr, first);
        addForward(p * 2 + 1, mid, r, ql, qr, first);

        sum[p] = (sum[p * 2] + sum[p * 2 + 1]) % MOD;
    }

    void addBackward(int p, int l, int r,
                     int ql, int qr, ll last) {
        if (qr <= l || r <= ql)
            return;

        if (ql <= l && r <= qr) {
            ll a = last * powers[qr - r] % MOD;
            applyBackward(p, l, r, a);
            return;
        }

        push(p, l, r);

        int mid = (l + r) / 2;

        addBackward(p * 2, l, mid, ql, qr, last);
        addBackward(p * 2 + 1, mid, r, ql, qr, last);

        sum[p] = (sum[p * 2] + sum[p * 2 + 1]) % MOD;
    }

    ll query(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql)
            return 0;

        if (ql <= l && r <= qr)
            return sum[p];

        push(p, l, r);

        int mid = (l + r) / 2;

        return (
            query(p * 2, l, mid, ql, qr) +
            query(p * 2 + 1, mid, r, ql, qr)
        ) % MOD;
    }

public:
    SegmentTree(int size, const vector<ll>& powers_,
                const vector<ll>& geom_)
        : n(size), powers(powers_), geom(geom_) {
        sum.assign(4 * n, 0);
        lazyForward.assign(4 * n, 0);
        lazyBackward.assign(4 * n, 0);
    }

    void addForward(int l, int r, ll first) {
        if (l < r)
            addForward(1, 0, n, l, r, norm(first));
    }

    void addBackward(int l, int r, ll last) {
        if (l < r)
            addBackward(1, 0, n, l, r, norm(last));
    }

    ll rangeSum(int l, int r) {
        if (l >= r)
            return 0;

        return query(1, 0, n, l, r);
    }
};

struct Update {
    int u, v;
    ll x;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll R;
    cin >> n >> R;

    R = norm(R);

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int U, Q;
    cin >> U >> Q;

    vector<Update> updates(U);

    for (auto& op : updates) {
        cin >> op.u >> op.v >> op.x;
        --op.u;
        --op.v;
    }

    vector<pair<int, int>> queries(Q);

    for (auto& op : queries) {
        cin >> op.first >> op.second;
        --op.first;
        --op.second;
    }

    vector<ll> powers(n + 1), geom(n + 1);

    powers[0] = 1;
    geom[0] = 0;

    for (int i = 1; i <= n; i++) {
        powers[i] = powers[i - 1] * R % MOD;
        geom[i] = (geom[i - 1] + powers[i - 1]) % MOD;
    }

    vector<int> parent(n, -1), depth(n, 0), order;
    order.reserve(n);

    vector<int> st = {0};
    parent[0] = 0;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        order.push_back(u);

        for (int v : adj[u]) {
            if (v == parent[u])
                continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }

    vector<int> subtree(n, 1), heavy(n, -1);

    for (int i = n - 1; i > 0; i--) {
        int u = order[i];
        int p = parent[u];

        subtree[p] += subtree[u];

        if (heavy[p] == -1 ||
            subtree[u] > subtree[heavy[p]]) {
            heavy[p] = u;
        }
    }

    vector<int> head(n), pos(n);
    int timer = 0;

    vector<pair<int, int>> chains = {{0, 0}};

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

    SegmentTree seg(n, powers, geom);

    auto updatePath = [&](int start, int finish, ll x) {
        int u = start, v = finish;
        ll cur = norm(x);

        vector<pair<int, int>> rightSegments;

        while (head[u] != head[v]) {
            if (depth[head[u]] >= depth[head[v]]) {
                int l = pos[head[u]];
                int r = pos[u] + 1;
                int len = r - l;

                seg.addBackward(l, r, cur);

                cur = cur * powers[len] % MOD;
                u = parent[head[u]];
            } else {
                rightSegments.push_back({
                    pos[head[v]], pos[v] + 1
                });

                v = parent[head[v]];
            }
        }

        if (depth[u] >= depth[v]) {
            int l = pos[v];
            int r = pos[u] + 1;
            int len = r - l;

            seg.addBackward(l, r, cur);
            cur = cur * powers[len] % MOD;
        } else {
            int l = pos[u];
            int r = pos[v] + 1;
            int len = r - l;

            seg.addForward(l, r, cur);
            cur = cur * powers[len] % MOD;
        }

        for (int i = (int)rightSegments.size() - 1; i >= 0; i--) {
            int l = rightSegments[i].first;
            int r = rightSegments[i].second;
            int len = r - l;

            seg.addForward(l, r, cur);
            cur = cur * powers[len] % MOD;
        }
    };

    auto queryPath = [&](int u, int v) {
        ll result = 0;

        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]])
                swap(u, v);

            result += seg.rangeSum(pos[head[u]], pos[u] + 1);
            result %= MOD;

            u = parent[head[u]];
        }

        if (depth[u] > depth[v])
            swap(u, v);

        result += seg.rangeSum(pos[u], pos[v] + 1);

        return result % MOD;
    };

    for (const auto& op : updates)
        updatePath(op.u, op.v, op.x);

    for (const auto& op : queries)
        cout << queryPath(op.first, op.second) << '\n';

    return 0;
}
