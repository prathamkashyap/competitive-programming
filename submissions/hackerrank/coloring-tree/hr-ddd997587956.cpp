#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Query {
    int l, r, id;
};

class Fenwick {
    int n;
    vector<int> bit;

public:
    explicit Fenwick(int size) : n(size), bit(size + 1, 0) {}

    void update(int index, int delta) {
        for (int i = index + 1; i <= n; i += i & -i)
            bit[i] += delta;
    }

    int prefixSum(int count) const {
        int result = 0;

        for (int i = count; i > 0; i -= i & -i)
            result += bit[i];

        return result;
    }

    int rangeSum(int l, int r) const {
        return prefixSum(r) - prefixSum(l);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, root;
    cin >> n >> m >> root;
    --root;

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> color(n);

    for (int i = 0; i < n; i++)
        cin >> color[i];

    vector<int> sortedColors = color;

    sort(sortedColors.begin(), sortedColors.end());
    sortedColors.erase(
        unique(sortedColors.begin(), sortedColors.end()),
        sortedColors.end()
    );

    for (int &c : color) {
        c = lower_bound(
            sortedColors.begin(),
            sortedColors.end(),
            c
        ) - sortedColors.begin();
    }

    vector<int> parent(n, -1);
    vector<int> order;
    order.reserve(n);

    vector<int> st;
    st.push_back(root);
    parent[root] = root;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        order.push_back(u);

        for (int v : adj[u]) {
            if (parent[v] != -1)
                continue;

            parent[v] = u;
            st.push_back(v);
        }
    }

    vector<int> tin(n), subtreeSize(n, 1);

    for (int i = 0; i < n; i++)
        tin[order[i]] = i;

    for (int i = n - 1; i > 0; i--) {
        int u = order[i];
        subtreeSize[parent[u]] += subtreeSize[u];
    }

    vector<Query> queries(m);

    for (int i = 0; i < m; i++) {
        int u;
        cin >> u;
        --u;

        queries[i] = {
            tin[u],
            tin[u] + subtreeSize[u],
            i
        };
    }

    sort(queries.begin(), queries.end(),
         [](const Query &a, const Query &b) {
             return a.r < b.r;
         });

    Fenwick bit(n);
    vector<int> last(sortedColors.size(), -1);
    vector<int> answer(m);

    int current = 0;

    for (const Query &q : queries) {
        while (current < q.r) {
            int c = color[order[current]];

            if (last[c] != -1)
                bit.update(last[c], -1);

            bit.update(current, 1);
            last[c] = current;
            current++;
        }

        answer[q.id] = bit.rangeSum(q.l, q.r);
    }

    for (int result : answer)
        cout << result << '\n';

    return 0;
}
