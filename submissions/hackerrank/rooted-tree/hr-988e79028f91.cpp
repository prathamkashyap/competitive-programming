#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

struct SegmentTree {
    int n;

    vector<ll> sum;
    vector<ll> lazyConst;
    vector<ll> lazyDepth;
    vector<ll> depthSum;

    SegmentTree(const vector<ll>& depth) {
        n = (int)depth.size();

        sum.assign(4 * n, 0);
        lazyConst.assign(4 * n, 0);
        lazyDepth.assign(4 * n, 0);
        depthSum.assign(4 * n, 0);

        build(1, 0, n - 1, depth);
    }

    void build(int node, int l, int r, const vector<ll>& depth) {
        if (l == r) {
            depthSum[node] = depth[l] % MOD;
            return;
        }

        int mid = (l + r) / 2;

        build(node * 2, l, mid, depth);
        build(node * 2 + 1, mid + 1, r, depth);

        depthSum[node] =
            (depthSum[node * 2] + depthSum[node * 2 + 1]) % MOD;
    }

    void apply(int node, int l, int r, ll c, ll d) {
        c %= MOD;
        d %= MOD;

        sum[node] = (
            sum[node]
            + c * (r - l + 1LL)
            + d * depthSum[node]
        ) % MOD;

        lazyConst[node] = (lazyConst[node] + c) % MOD;
        lazyDepth[node] = (lazyDepth[node] + d) % MOD;
    }

    void push(int node, int l, int r) {
        if (l == r)
            return;

        if (lazyConst[node] == 0 && lazyDepth[node] == 0)
            return;

        int mid = (l + r) / 2;

        apply(
            node * 2,
            l,
            mid,
            lazyConst[node],
            lazyDepth[node]
        );

        apply(
            node * 2 + 1,
            mid + 1,
            r,
            lazyConst[node],
            lazyDepth[node]
        );

        lazyConst[node] = 0;
        lazyDepth[node] = 0;
    }

    void update(
        int node,
        int l,
        int r,
        int ql,
        int qr,
        ll c,
        ll d
    ) {
        if (qr < l || r < ql)
            return;

        if (ql <= l && r <= qr) {
            apply(node, l, r, c, d);
            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        update(node * 2, l, mid, ql, qr, c, d);
        update(node * 2 + 1, mid + 1, r, ql, qr, c, d);

        sum[node] =
            (sum[node * 2] + sum[node * 2 + 1]) % MOD;
    }

    void update(int l, int r, ll c, ll d) {
        if (l <= r)
            update(1, 0, n - 1, l, r, c, d);
    }

    ll query(
        int node,
        int l,
        int r,
        int ql,
        int qr
    ) {
        if (qr < l || r < ql)
            return 0;

        if (ql <= l && r <= qr)
            return sum[node];

        push(node, l, r);

        int mid = (l + r) / 2;

        return (
            query(node * 2, l, mid, ql, qr)
            + query(node * 2 + 1, mid + 1, r, ql, qr)
        ) % MOD;
    }

    ll query(int l, int r) {
        if (l > r)
            return 0;

        return query(1, 0, n - 1, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q, R;
    cin >> N >> Q >> R;

    vector<vector<int>> graph(N + 1);

    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // ------------------------------------------------------------
    // Root the tree at R
    // ------------------------------------------------------------

    vector<int> parent(N + 1, 0);
    vector<int> depth(N + 1, 0);
    vector<int> subtreeSize(N + 1, 1);
    vector<int> heavy(N + 1, -1);
    vector<int> order;

    order.reserve(N);

    parent[R] = -1;

    vector<int> stack;
    stack.push_back(R);

    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();

        order.push_back(u);

        for (int v : graph[u]) {
            if (v == parent[u])
                continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;

            stack.push_back(v);
        }
    }

    // Subtree sizes + heavy child
    for (int i = N - 1; i > 0; i--) {
        int u = order[i];
        int p = parent[u];

        subtreeSize[p] += subtreeSize[u];

        if (heavy[p] == -1 ||
            subtreeSize[u] > subtreeSize[heavy[p]]) {
            heavy[p] = u;
        }
    }

    // ------------------------------------------------------------
    // Heavy-Light Decomposition
    // ------------------------------------------------------------

    vector<int> head(N + 1);
    vector<int> position(N + 1);
    vector<int> nodeAtPosition(N);

    int currentPos = 0;

    vector<pair<int, int>> chains;
    chains.push_back({R, R});

    while (!chains.empty()) {
        auto [start, chainHead] = chains.back();
        chains.pop_back();

        int u = start;

        while (u != -1) {
            head[u] = chainHead;
            position[u] = currentPos;
            nodeAtPosition[currentPos] = u;
            currentPos++;

            for (int v : graph[u]) {
                if (parent[v] == u && v != heavy[u]) {
                    chains.push_back({v, v});
                }
            }

            u = heavy[u];
        }
    }

    // Depth values in HLD order
    vector<ll> depthOrdered(N);

    for (int i = 0; i < N; i++)
        depthOrdered[i] = depth[nodeAtPosition[i]];

    SegmentTree seg(depthOrdered);

    auto normalize = [](ll x) -> ll {
        x %= MOD;

        if (x < 0)
            x += MOD;

        return x;
    };

    // ------------------------------------------------------------
    // Path sum query
    // ------------------------------------------------------------

    auto pathQuery = [&](int u, int v) -> ll {
        ll answer = 0;

        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]])
                swap(u, v);

            answer += seg.query(
                position[head[u]],
                position[u]
            );

            answer %= MOD;

            u = parent[head[u]];
        }

        if (depth[u] > depth[v])
            swap(u, v);

        answer += seg.query(
            position[u],
            position[v]
        );

        answer %= MOD;

        return answer;
    };

    // ------------------------------------------------------------
    // Queries
    // ------------------------------------------------------------

    while (Q--) {
        char type;
        cin >> type;

        if (type == 'U') {
            int T;
            ll V, K;

            cin >> T >> V >> K;

            /*
                For descendant u of T:

                distance(T,u) = depth[u] - depth[T]

                Added value:
                    V + K * (depth[u] - depth[T])

                = K * depth[u]
                  + (V - K * depth[T])

                Therefore:
                    constant = V - K * depth[T]
                    depth coefficient = K
            */

            ll constantPart =
                normalize(
                    V - (K % MOD) * (depth[T] % MOD)
                );

            ll depthPart = K % MOD;

            int l = position[T];
            int r = position[T] + subtreeSize[T] - 1;

            seg.update(
                l,
                r,
                constantPart,
                depthPart
            );
        }
        else if (type == 'Q') {
            int A, B;
            cin >> A >> B;

            cout << pathQuery(A, B) << '\n';
        }
    }

    return 0;
}
