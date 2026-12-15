#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Fenwick {
    int n;
    vector<long long> tree;

public:
    Fenwick(int n) : n(n), tree(n + 2, 0) {}

    void add(int index, long long value) {
        for (index++; index <= n + 1; index += index & -index)
            tree[index] += value;
    }

    void rangeAdd(int l, int r, long long value) {
        add(l, value);
        add(r + 1, -value);
    }

    long long query(int index) {
        long long result = 0;

        for (index++; index > 0; index -= index & -index)
            result += tree[index];

        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> graph(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int LOG = 1;
    while ((1 << LOG) <= n)
        LOG++;

    vector<vector<int>> up(LOG, vector<int>(n));
    vector<int> depth(n);
    vector<int> parent(n, -1);
    vector<int> tin(n), tout(n);

    int timer = 0;

    vector<pair<int, int>> stack;
    stack.push_back({0, 0});
    parent[0] = 0;

    while (!stack.empty()) {
        int u = stack.back().first;
        int state = stack.back().second;

        if (state == 0) {
            tin[u] = timer++;
            stack.back().second = 1;

            for (int i = (int)graph[u].size() - 1; i >= 0; i--) {
                int v = graph[u][i];

                if (v == parent[u])
                    continue;

                parent[v] = u;
                depth[v] = depth[u] + 1;
                stack.push_back({v, 0});
            }
        } else {
            tout[u] = timer - 1;
            stack.pop_back();
        }
    }

    for (int i = 0; i < n; i++)
        up[0][i] = parent[i];

    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i < n; i++)
            up[j][i] = up[j - 1][up[j - 1][i]];
    }

    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v])
            swap(u, v);

        int diff = depth[u] - depth[v];

        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j))
                u = up[j][u];
        }

        if (u == v)
            return u;

        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][u] != up[j][v]) {
                u = up[j][u];
                v = up[j][v];
            }
        }

        return parent[u];
    };

    Fenwick bit(n + 1);
    vector<long long> value(n, 0);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u;
            long long x;
            cin >> u >> x;

            long long delta = x - value[u];
            value[u] = x;

            bit.rangeAdd(tin[u], tout[u], delta);
        } else {
            int u, v;
            cin >> u >> v;

            int w = lca(u, v);

            long long rootU = bit.query(tin[u]);
            long long rootV = bit.query(tin[v]);
            long long rootW = bit.query(tin[w]);

            long long answer = rootU + rootV - 2 * rootW + value[w];

            cout << answer << '\n';
        }
    }

    return 0;
}
