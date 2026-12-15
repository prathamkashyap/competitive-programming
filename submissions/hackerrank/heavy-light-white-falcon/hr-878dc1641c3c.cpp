#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class SegmentTree {
    int n;
    vector<int> tree;

public:
    SegmentTree(int size) {
        n = 1;
        while (n < size)
            n <<= 1;

        tree.assign(2 * n, 0);
    }

    void update(int pos, int value) {
        pos += n;
        tree[pos] = value;

        for (pos >>= 1; pos; pos >>= 1)
            tree[pos] = max(tree[pos << 1], tree[pos << 1 | 1]);
    }

    int query(int left, int right) {
        if (left > right)
            return 0;

        left += n;
        right += n;

        int result = 0;

        while (left <= right) {
            if (left & 1)
                result = max(result, tree[left++]);

            if (!(right & 1))
                result = max(result, tree[right--]);

            left >>= 1;
            right >>= 1;
        }

        return result;
    }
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

    vector<int> stack;
    stack.push_back(0);
    parent[0] = 0;

    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();

        order.push_back(u);

        for (int v : adj[u]) {
            if (v == parent[u])
                continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;
            stack.push_back(v);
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

    int currentPos = 0;

    for (int u : order) {
        if (u != 0 && heavy[parent[u]] == u)
            continue;

        int v = u;

        while (v != -1) {
            head[v] = u;
            pos[v] = currentPos++;

            v = heavy[v];
        }
    }

    SegmentTree seg(n);

    auto queryPath = [&](int u, int v) {
        int answer = 0;

        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]])
                swap(u, v);

            answer = max(
                answer,
                seg.query(pos[head[u]], pos[u])
            );

            u = parent[head[u]];
        }

        if (depth[u] > depth[v])
            swap(u, v);

        answer = max(
            answer,
            seg.query(pos[u], pos[v])
        );

        return answer;
    };

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u, x;
            cin >> u >> x;

            seg.update(pos[u], x);
        }
        else {
            int u, v;
            cin >> u >> v;

            cout << queryPath(u, v) << '\n';
        }
    }

    return 0;
}
