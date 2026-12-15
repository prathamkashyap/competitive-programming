#include <algorithm>
#include <iostream>
#include <numeric>
#include <stack>
#include <vector>

using namespace std;

struct Edge {
    int u, v, w;
};

class Fenwick {
private:
    int n;
    vector<int> bit;

public:
    explicit Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, int val) {
        for (++idx; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
        }
    }

    int sumPrefix(int idx) const {
        int result = 0;

        for (++idx; idx > 0; idx -= idx & -idx) {
            result += bit[idx];
        }

        return result;
    }

    int rangeSum(int l, int r) const {
        return sumPrefix(r) - (l ? sumPrefix(l - 1) : 0);
    }
};

class DSU {
private:
    vector<int> parent, sz;

public:
    explicit DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return false;
        }

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<int> t(n);

    for (int& x : t) {
        cin >> x;
    }

    vector<Edge> edges(m);

    for (Edge& e : edges) {
        cin >> e.u >> e.v >> e.w;
        --e.u;
        --e.v;
    }

    sort(edges.begin(), edges.end(),
         [](const Edge& a, const Edge& b) {
             return a.w < b.w;
         });

    int maxNodes = 2 * n - 1;

    vector<int> leftChild(maxNodes, -1);
    vector<int> rightChild(maxNodes, -1);
    vector<int> treeParent(maxNodes, -1);
    vector<int> nodeWeight(maxNodes, 0);

    vector<int> componentRoot(n);

    iota(componentRoot.begin(), componentRoot.end(), 0);

    DSU dsu(n);

    int nodeCount = n;

    // Construct the Kruskal Reconstruction Forest.
    for (const Edge& e : edges) {
        int a = dsu.find(e.u);
        int b = dsu.find(e.v);

        if (a == b) {
            continue;
        }

        int node = nodeCount++;

        int x = componentRoot[a];
        int y = componentRoot[b];

        leftChild[node] = x;
        rightChild[node] = y;

        treeParent[x] = node;
        treeParent[y] = node;

        nodeWeight[node] = e.w;

        dsu.unite(a, b);

        int root = dsu.find(a);
        componentRoot[root] = node;
    }

    // Identify the roots of all reconstruction trees.
    vector<int> roots;

    for (int i = 0; i < n; ++i) {
        if (dsu.find(i) == i) {
            roots.push_back(componentRoot[i]);
        }
    }

    // Obtain a DFS order of the original city vertices.
    vector<int> leafOrder;
    leafOrder.reserve(n);

    vector<int> L(nodeCount, -1);
    vector<int> R(nodeCount, -1);

    vector<int> st;

    for (int root : roots) {
        st.push_back(root);

        while (!st.empty()) {
            int v = st.back();
            st.pop_back();

            if (v < n) {
                int pos = static_cast<int>(leafOrder.size());

                leafOrder.push_back(v);
                L[v] = R[v] = pos;
            } else {
                st.push_back(rightChild[v]);
                st.push_back(leftChild[v]);
            }
        }
    }

    // Calculate the contiguous leaf interval for each merge node.
    for (int v = n; v < nodeCount; ++v) {
        L[v] = min(L[leftChild[v]], L[rightChild[v]]);
        R[v] = max(R[leftChild[v]], R[rightChild[v]]);
    }

    // Group reconstruction nodes by their right interval endpoint.
    vector<int> head(n, -1);
    vector<int> nextNode(nodeCount, -1);

    for (int v = 0; v < nodeCount; ++v) {
        nextNode[v] = head[R[v]];
        head[R[v]] = v;
    }

    // Coordinate-compress the building types.
    vector<int> values = t;

    sort(values.begin(), values.end());

    values.erase(
        unique(values.begin(), values.end()),
        values.end()
    );

    vector<int> compressed(n);

    for (int i = 0; i < n; ++i) {
        compressed[i] = lower_bound(
            values.begin(),
            values.end(),
            t[i]
        ) - values.begin();
    }

    // Count distinct building types in every reconstruction subtree.
    vector<int> last(values.size(), -1);
    vector<int> distinct(nodeCount, 0);

    Fenwick fenwick(n);

    for (int pos = 0; pos < n; ++pos) {
        int city = leafOrder[pos];
        int color = compressed[city];

        if (last[color] != -1) {
            fenwick.add(last[color], -1);
        }

        fenwick.add(pos, 1);
        last[color] = pos;

        for (int v = head[pos]; v != -1; v = nextNode[v]) {
            distinct[v] = fenwick.rangeSum(L[v], R[v]);
        }
    }

    // Build binary lifting tables.
    int LOG = 1;

    while ((1LL << LOG) <= nodeCount) {
        ++LOG;
    }

    vector<vector<int>> up(
        LOG, vector<int>(nodeCount, -1)
    );

    vector<int> depth(nodeCount, 0);

    for (int v = 0; v < nodeCount; ++v) {
        up[0][v] = treeParent[v];
    }

    // Calculate depths iteratively.
    for (int root : roots) {
        vector<int> stackNodes(1, root);

        while (!stackNodes.empty()) {
            int v = stackNodes.back();
            stackNodes.pop_back();

            if (v >= n) {
                int a = leftChild[v];
                int b = rightChild[v];

                depth[a] = depth[v] + 1;
                depth[b] = depth[v] + 1;

                stackNodes.push_back(a);
                stackNodes.push_back(b);
            }
        }
    }

    for (int j = 1; j < LOG; ++j) {
        for (int v = 0; v < nodeCount; ++v) {
            int p = up[j - 1][v];

            if (p != -1) {
                up[j][v] = up[j - 1][p];
            }
        }
    }

    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) {
            swap(a, b);
        }

        int diff = depth[a] - depth[b];

        for (int j = 0; j < LOG; ++j) {
            if (diff & (1 << j)) {
                a = up[j][a];
            }
        }

        if (a == b) {
            return a;
        }

        for (int j = LOG - 1; j >= 0; --j) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }

        return up[0][a];
    };

    // Answer queries.
    while (q--) {
        int x, y, k;
        cin >> x >> y >> k;

        --x;
        --y;

        // Cities in different connected components.
        if (dsu.find(x) != dsu.find(y)) {
            cout << -1 << '\n';
            continue;
        }

        int v = lca(x, y);

        // The first connecting component already has enough types.
        if (distinct[v] >= k) {
            cout << nodeWeight[v] << '\n';
            continue;
        }

        // Find the first ancestor whose component has >= k types.
        for (int j = LOG - 1; j >= 0; --j) {
            int a = up[j][v];

            if (a != -1 && distinct[a] < k) {
                v = a;
            }
        }

        int answerNode = up[0][v];

        if (answerNode == -1) {
            cout << -1 << '\n';
        } else {
            cout << nodeWeight[answerNode] << '\n';
        }
    }

    return 0;
}
