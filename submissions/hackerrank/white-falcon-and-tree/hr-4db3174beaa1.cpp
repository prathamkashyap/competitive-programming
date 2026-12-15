#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1000000007LL;

ll norm(ll x) {
    x %= MOD;
    return x < 0 ? x + MOD : x;
}

struct Info {
    ll a, fwd, rev;
};

Info combineInfo(const Info& l, const Info& r) {
    return {
        l.a * r.a % MOD,
        (r.a * l.fwd + r.fwd) % MOD,
        (l.a * r.rev + l.rev) % MOD
    };
}

struct Tag {
    vector<ll> a, b;

    Tag(ll x, ll y, int levels) {
        a.resize(levels);
        b.resize(levels);
        a[0] = norm(x);
        b[0] = norm(y);

        for (int i = 1; i < levels; i++) {
            b[i] = (a[i - 1] * b[i - 1] + b[i - 1]) % MOD;
            a[i] = a[i - 1] * a[i - 1] % MOD;
        }
    }
};

class SegmentTree {
    int n, levels;
    vector<Info> tree;
    vector<int> lazy;
    vector<Tag>& tags;

    void pull(int p) {
        tree[p] = combineInfo(tree[p * 2], tree[p * 2 + 1]);
    }

    void apply(int p, int level, int id) {
        tree[p] = {
            tags[id].a[level],
            tags[id].b[level],
            tags[id].b[level]
        };
        lazy[p] = id;
    }

    void push(int p, int level) {
        if (lazy[p] == -1 || level == 0)
            return;

        int id = lazy[p];
        apply(p * 2, level - 1, id);
        apply(p * 2 + 1, level - 1, id);
        lazy[p] = -1;
    }

    void build(int p, int l, int r,
               const vector<pair<ll, ll>>& values, int level) {
        if (r - l == 1) {
            if (l < (int)values.size())
                tree[p] = {values[l].first, values[l].second,
                           values[l].second};
            else
                tree[p] = {1, 0, 0};
            return;
        }

        int mid = (l + r) / 2;
        build(p * 2, l, mid, values, level - 1);
        build(p * 2 + 1, mid, r, values, level - 1);
        pull(p);
    }

    void update(int p, int l, int r, int ql, int qr,
                int id, int level) {
        if (qr <= l || r <= ql)
            return;

        if (ql <= l && r <= qr) {
            apply(p, level, id);
            return;
        }

        push(p, level);
        int mid = (l + r) / 2;

        update(p * 2, l, mid, ql, qr, id, level - 1);
        update(p * 2 + 1, mid, r, ql, qr, id, level - 1);
        pull(p);
    }

    Info query(int p, int l, int r, int ql, int qr, int level) {
        if (qr <= l || r <= ql)
            return {1, 0, 0};

        if (ql <= l && r <= qr)
            return tree[p];

        push(p, level);
        int mid = (l + r) / 2;

        Info left = query(p * 2, l, mid, ql, qr, level - 1);
        Info right = query(p * 2 + 1, mid, r, ql, qr, level - 1);

        return combineInfo(left, right);
    }

public:
    SegmentTree(const vector<pair<ll, ll>>& values, vector<Tag>& t)
        : tags(t) {
        n = 1;
        levels = 1;

        while (n < (int)values.size()) {
            n <<= 1;
            levels++;
        }

        tree.assign(4 * n, {1, 0, 0});
        lazy.assign(4 * n, -1);
        build(1, 0, n, values, levels - 1);
    }

    int getLevels() const {
        return levels;
    }

    void update(int l, int r, int id) {
        if (l < r)
            update(1, 0, n, l, r, id, levels - 1);
    }

    Info query(int l, int r) {
        return query(1, 0, n, l, r, levels - 1);
    }
};

struct PathSegment {
    int l, r;
    bool reversed;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<ll, ll>> functions(n);

    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        functions[i] = {norm(a), norm(b)};
    }

    vector<vector<int>> graph(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector<int> parent(n, -1), depth(n, 0), order;
    order.reserve(n);

    vector<int> st = {0};
    parent[0] = 0;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);

        for (int v : graph[u]) {
            if (v == parent[u])
                continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }

    vector<int> sz(n, 1), heavy(n, -1);

    for (int i = n - 1; i >= 1; i--) {
        int u = order[i], p = parent[u];
        sz[p] += sz[u];

        if (heavy[p] == -1 || sz[u] > sz[heavy[p]])
            heavy[p] = u;
    }

    vector<int> head(n), pos(n);
    int timer = 0;
    vector<pair<int, int>> chains = {{0, 0}};

    while (!chains.empty()) {
        auto [start, h] = chains.back();
        chains.pop_back();

        for (int u = start; u != -1; u = heavy[u]) {
            head[u] = h;
            pos[u] = timer++;

            for (int v : graph[u]) {
                if (parent[v] == u && v != heavy[u])
                    chains.push_back({v, v});
            }
        }
    }

    vector<pair<ll, ll>> base(n);

    for (int u = 0; u < n; u++)
        base[pos[u]] = functions[u];

    vector<Tag> tags;
    SegmentTree seg(base, tags);

    auto getPath = [&](int source, int target) {
        vector<PathSegment> left, right;
        int u = source, v = target;

        while (head[u] != head[v]) {
            if (depth[head[u]] >= depth[head[v]]) {
                left.push_back({pos[head[u]], pos[u] + 1, true});
                u = parent[head[u]];
            } else {
                right.push_back({pos[head[v]], pos[v] + 1, false});
                v = parent[head[v]];
            }
        }

        if (depth[u] >= depth[v])
            left.push_back({pos[v], pos[u] + 1, true});
        else
            right.push_back({pos[u], pos[v] + 1, false});

        for (auto it = right.rbegin(); it != right.rend(); ++it)
            left.push_back(*it);

        return left;
    };

    int q;
    cin >> q;

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u, v;
            ll a, b;
            cin >> u >> v >> a >> b;
            --u;
            --v;

            tags.emplace_back(a, b, seg.getLevels());
            int id = (int)tags.size() - 1;

            for (const auto& s : getPath(u, v))
                seg.update(s.l, s.r, id);
        } else {
            int u, v;
            ll x;
            cin >> u >> v >> x;
            --u;
            --v;
            x = norm(x);

            for (const auto& s : getPath(u, v)) {
                Info result = seg.query(s.l, s.r);
                x = (result.a * x +
                     (s.reversed ? result.rev : result.fwd)) % MOD;
            }

            cout << x << '\n';
        }
    }

    return 0;
}
