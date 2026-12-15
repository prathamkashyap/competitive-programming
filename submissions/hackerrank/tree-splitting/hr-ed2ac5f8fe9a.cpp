#include <bits/stdc++.h>
using namespace std;

struct Node {
    Node *left = nullptr, *right = nullptr, *parent = nullptr;
    int priority, size = 1, sum, value;

    Node(int value, int priority)
        : priority(priority), sum(value), value(value) {}
};

int getSize(Node* t) {
    return t ? t->size : 0;
}

int getSum(Node* t) {
    return t ? t->sum : 0;
}

void pull(Node* t) {
    if (!t) return;

    t->size = 1 + getSize(t->left) + getSize(t->right);
    t->sum = t->value + getSum(t->left) + getSum(t->right);

    if (t->left) t->left->parent = t;
    if (t->right) t->right->parent = t;
}

Node* merge(Node* a, Node* b) {
    if (!a || !b) {
        Node* t = a ? a : b;
        if (t) t->parent = nullptr;
        return t;
    }

    if (a->priority > b->priority) {
        a->right = merge(a->right, b);
        pull(a);
        a->parent = nullptr;
        return a;
    }

    b->left = merge(a, b->left);
    pull(b);
    b->parent = nullptr;
    return b;
}

pair<Node*, Node*> split(Node* t, int k) {
    if (!t) return {nullptr, nullptr};

    if (getSize(t->left) >= k) {
        auto [a, b] = split(t->left, k);

        t->left = b;
        pull(t);
        t->parent = nullptr;

        if (a) a->parent = nullptr;

        return {a, t};
    }

    auto [a, b] = split(
        t->right, k - getSize(t->left) - 1
    );

    t->right = a;
    pull(t);
    t->parent = nullptr;

    if (b) b->parent = nullptr;

    return {t, b};
}

Node* getRoot(Node* t) {
    while (t->parent) {
        t = t->parent;
    }

    return t;
}

int getPosition(Node* t) {
    int pos = getSize(t->left);

    while (t->parent) {
        Node* p = t->parent;

        if (p->right == t) {
            pos += getSize(p->left) + 1;
        }

        t = p;
    }

    return pos;
}

void cut(Node* a, Node* b) {
    Node* root = getRoot(a);

    int l = getPosition(a);
    int r = getPosition(b);

    if (l > r) swap(l, r);

    auto [prefix, rest] = split(root, l);
    auto [firstEdge, remaining] = split(rest, 1);
    auto [middle, tail] = split(remaining, r - l - 1);
    auto [secondEdge, suffix] = split(tail, 1);

    merge(prefix, suffix);
}

vector<int> treeSplitting(int n, vector<vector<int>> edges,
                          vector<int> queries) {
    mt19937 rng(712367821);

    vector<Node> pool;
    pool.reserve(3 * n);

    auto createNode = [&](int value) -> Node* {
        pool.emplace_back(value, rng());
        return &pool.back();
    };

    vector<vector<pair<int, int>>> adj(n + 1);

    vector<Node*> vertices(n + 1);
    vector<Node*> forward(n - 1);
    vector<Node*> backward(n - 1);

    vector<bool> removed(n + 1, false);
    vector<bool> edgeRemoved(n - 1, false);

    for (int i = 1; i <= n; i++) {
        vertices[i] = createNode(1);
    }

    for (int i = 0; i < n - 1; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back({v, i});
        adj[v].push_back({u, i});

        forward[i] = createNode(0);
        backward[i] = createNode(0);
    }

    struct Frame {
        int u, parent, edge, next;
    };

    vector<Frame> st;
    st.reserve(n);

    Node* root = vertices[1];

    st.push_back({1, 0, -1, 0});

    while (!st.empty()) {
        Frame& f = st.back();

        if (f.next == (int)adj[f.u].size()) {
            int id = f.edge;
            st.pop_back();

            if (id != -1) {
                root = merge(root, backward[id]);
            }

            continue;
        }

        auto [v, id] = adj[f.u][f.next++];

        if (v == f.parent) continue;

        root = merge(root, forward[id]);
        root = merge(root, vertices[v]);

        st.push_back({v, f.u, id, 0});
    }

    vector<int> ans;
    ans.reserve(queries.size());

    int last = 0;

    for (int q : queries) {
        int v = q ^ last;

        last = getSum(getRoot(vertices[v]));
        ans.push_back(last);

        removed[v] = true;

        for (auto [u, id] : adj[v]) {
            if (!edgeRemoved[id]) {
                cut(forward[id], backward[id]);
                edgeRemoved[id] = true;
            }
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> edges(n - 1, vector<int>(2));

    for (int i = 0; i < n - 1; i++) {
        cin >> edges[i][0] >> edges[i][1];
    }

    int m;
    cin >> m;

    vector<int> queries(m);

    for (int& q : queries) {
        cin >> q;
    }

    vector<int> ans = treeSplitting(n, edges, queries);

    for (int x : ans) {
        cout << x << '\n';
    }

    return 0;
}
