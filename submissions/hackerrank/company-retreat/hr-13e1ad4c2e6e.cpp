#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int INF = 1000000000;

struct SegmentTree {
    int n;
    vector<int> tree;

    SegmentTree(int n) : n(n), tree(4 * n + 5, INF) {}

    void update(int node, int l, int r, int pos, int value) {
        if (l == r) {
            tree[node] = value;
            return;
        }

        int mid = (l + r) / 2;

        if (pos <= mid)
            update(node * 2, l, mid, pos, value);
        else
            update(node * 2 + 1, mid + 1, r, pos, value);

        tree[node] = min(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int pos, int value) {
        update(1, 1, n, pos, value);
    }

    int query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql)
            return INF;

        if (ql <= l && r <= qr)
            return tree[node];

        int mid = (l + r) / 2;

        return min(
            query(node * 2, l, mid, ql, qr),
            query(node * 2 + 1, mid + 1, r, ql, qr)
        );
    }

    int query(int l, int r) {
        if (l > r)
            return INF;

        return query(1, 1, n, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> children(n + 1);

    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        children[p].push_back(i);
    }

    // ------------------------------------------------------------
    // Tree traversal data
    // ------------------------------------------------------------

    int LOG = 1;

    while ((1 << LOG) <= n)
        LOG++;

    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0);
    vector<int> start(n + 1, 0);
    vector<int> finish(n + 1, 0);
    vector<int> leafDist(n + 1, INF);

    vector<int> order;
    order.reserve(n);

    // Iterative preorder traversal.
    // start[u] is preorder position.
    vector<int> stack;
    stack.push_back(1);

    int timer = 0;
    depth[1] = 1;
    up[0][1] = 0;

    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();

        start[u] = ++timer;
        order.push_back(u);

        for (int i = (int)children[u].size() - 1; i >= 0; i--) {
            int v = children[u][i];

            depth[v] = depth[u] + 1;
            up[0][v] = u;

            stack.push_back(v);
        }
    }

    // Binary lifting table.
    for (int j = 1; j < LOG; j++) {
        for (int u = 1; u <= n; u++) {
            up[j][u] = up[j - 1][up[j - 1][u]];
        }
    }

    // ------------------------------------------------------------
    // Compute:
    //   leafDist[u] = distance from u to nearest leaf below it
    //   finish[u]   = last preorder position in subtree(u)
    // ------------------------------------------------------------

    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];

        finish[u] = start[u];

        if (children[u].empty()) {
            leafDist[u] = 0;
        }

        for (int v : children[u]) {
            leafDist[u] = min(
                leafDist[u],
                leafDist[v] + 1
            );

            finish[u] = max(finish[u], finish[v]);
        }
    }

    // Nodes grouped by their distance to the nearest leaf.
    vector<vector<int>> byLeaf(n + 1);

    int leafCount = 0;

    for (int u = 1; u <= n; u++) {
        if (leafDist[u] == 0)
            leafCount++;

        byLeaf[leafDist[u]].push_back(u);
    }

    // ------------------------------------------------------------
    // Initially every leaf represents one group.
    // ------------------------------------------------------------

    SegmentTree seg(n);

    for (int u = 1; u <= n; u++) {
        if (leafDist[u] == 0)
            seg.update(start[u], depth[u]);
    }

    // ------------------------------------------------------------
    // Move k levels upward using binary lifting.
    // ------------------------------------------------------------

    auto jump = [&](int u, int k) {
        for (int j = 0; j < LOG; j++) {
            if (k & (1 << j))
                u = up[j][u];
        }

        return u;
    };

    // ------------------------------------------------------------
    // Calculate minimum number of groups when maximum group size
    // is 'group'.
    // ------------------------------------------------------------

    vector<int> answer(n + 1, 0);

    answer[1] = n;

    vector<int> activated;
    activated.reserve(n);

    for (int group = 2; group <= n; group++) {
        int groups = leafCount;

        priority_queue<pair<int, int>> pq;

        for (int u : byLeaf[group])
            pq.push({depth[u], u});

        activated.clear();

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            // The subtree must contain a leaf at distance >= group.
            if (leafDist[u] < group)
                continue;

            // There must not already be a selected ancestor/representative
            // inside this subtree closer than 'group'.
            if (seg.query(start[u], finish[u]) - depth[u] < group)
                continue;

            // Select this node as the beginning of a group.
            seg.update(start[u], depth[u]);
            activated.push_back(u);

            groups++;

            // If possible, move 'group' levels upward and consider
            // that ancestor as another candidate.
            if (depth[u] > group) {
                int ancestor = jump(u, group);

                if (ancestor > 0)
                    pq.push({depth[ancestor], ancestor});
            }
        }

        answer[group] = groups;

        // Undo temporary selections for the next group size.
        for (int u : activated)
            seg.update(start[u], INF);
    }

    // ------------------------------------------------------------
    // Calculate total retreat cost.
    // ------------------------------------------------------------

    const ll MOD = 1000000007LL;

    ll result = 0;

    for (int day = 0; day < m; day++) {
        ll cost;
        ll limit;

        cin >> cost >> limit;

        int groupLimit = (int)min<ll>(n, limit);

        result =
            (result +
             (cost % MOD) * answer[groupLimit]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
