#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

const long long MOD = 1000000007LL;

long long norm(long long x) {
    x %= MOD;
    if (x < 0)
        x += MOD;
    return x;
}

class SegmentTree {
    int n;
    vector<long long> sum, lazyA, lazyD;

    void apply(int p, int l, int r, long long a, long long d) {
        long long len = r - l;
        long long tri = (len * (len - 1) / 2) % MOD;

        sum[p] = norm(sum[p] + a * len % MOD + d * tri % MOD);
        lazyA[p] = norm(lazyA[p] + a);
        lazyD[p] = norm(lazyD[p] + d);
    }

    void push(int p, int l, int r) {
        if (r - l <= 1 || (lazyA[p] == 0 && lazyD[p] == 0))
            return;

        int mid = (l + r) / 2;

        apply(p * 2, l, mid, lazyA[p], lazyD[p]);

        long long rightA = norm(
            lazyA[p] + lazyD[p] * (mid - l) % MOD
        );

        apply(p * 2 + 1, mid, r, rightA, lazyD[p]);

        lazyA[p] = 0;
        lazyD[p] = 0;
    }

    void add(int p, int l, int r, int ql, int qr,
             long long a, long long d) {
        if (qr <= l || r <= ql)
            return;

        if (ql <= l && r <= qr) {
            long long first = norm(a + d * (l - ql) % MOD);
            apply(p, l, r, first, d);
            return;
        }

        push(p, l, r);

        int mid = (l + r) / 2;

        add(p * 2, l, mid, ql, qr, a, d);
        add(p * 2 + 1, mid, r, ql, qr, a, d);

        sum[p] = norm(sum[p * 2] + sum[p * 2 + 1]);
    }

    long long query(int p, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql)
            return 0;

        if (ql <= l && r <= qr)
            return sum[p];

        push(p, l, r);

        int mid = (l + r) / 2;

        return norm(
            query(p * 2, l, mid, ql, qr) +
            query(p * 2 + 1, mid, r, ql, qr)
        );
    }

public:
    SegmentTree(int size) : n(size) {
        sum.assign(4 * n, 0);
        lazyA.assign(4 * n, 0);
        lazyD.assign(4 * n, 0);
    }

    void addRange(int l, int r, long long first, long long diff) {
        if (l < r)
            add(1, 0, n, l, r, norm(first), norm(diff));
    }

    long long queryRange(int l, int r) {
        return query(1, 0, n, l, r);
    }
};

struct PathSegment {
    int l, r;
    bool reversed;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n, -1);
    vector<int> depth(n, 0);
    vector<int> subtree(n, 1);
    vector<int> heavy(n, -1);
    vector<int> order;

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

    for (int i = n - 1; i > 0; i--) {
        int u = order[i];
        int p = parent[u];

        subtree[p] += subtree[u];

        if (heavy[p] == -1 || subtree[u] > subtree[heavy[p]])
            heavy[p] = u;
    }

    vector<int> head(n);
    vector<int> pos(n);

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

    SegmentTree seg(n);

    auto getPathSegments = [&](int u, int v) {
        vector<PathSegment> left, right;

        while (head[u] != head[v]) {
            if (depth[head[u]] >= depth[head[v]]) {
                left.push_back({pos[head[u]], pos[u], true});
                u = parent[head[u]];
            } else {
                right.push_back({pos[head[v]], pos[v], false});
                v = parent[head[v]];
            }
        }

        if (depth[u] >= depth[v])
            left.push_back({pos[v], pos[u], true});
        else
            right.push_back({pos[u], pos[v], false});

        reverse(right.begin(), right.end());

        left.insert(left.end(), right.begin(), right.end());

        return left;
    };

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u, v;
            long long x;
            cin >> u >> v >> x;

            x = norm(x);

            vector<PathSegment> segments = getPathSegments(u, v);
            long long offset = 0;

            for (const auto& s : segments) {
                long long len = s.r - s.l + 1;
                long long first, diff;

                if (s.reversed) {
                    first = x * ((offset + len) % MOD) % MOD;
                    diff = norm(-x);
                } else {
                    first = x * ((offset + 1) % MOD) % MOD;
                    diff = x;
                }

                seg.addRange(s.l, s.r + 1, first, diff);
                offset += len;
            }
        } else {
            int u, v;
            cin >> u >> v;

            vector<PathSegment> segments = getPathSegments(u, v);

            long long answer = 0;

            for (const auto& s : segments)
                answer = norm(
                    answer + seg.queryRange(s.l, s.r + 1)
                );

            cout << answer << '\n';
        }
    }

    return 0;
}
