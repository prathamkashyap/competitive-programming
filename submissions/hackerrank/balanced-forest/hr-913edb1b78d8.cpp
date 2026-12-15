#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int id;
    long long value;
    long long sum;
    Node *parent;
    vector<Node*> children;

    Node(int id, long long value, Node* parent)
        : id(id), value(value), sum(0), parent(parent) {}
};

void deleteTree(Node* node) {
    if (!node) return;

    for (Node* child : node->children)
        deleteTree(child);

    delete node;
}

Node* buildTree(
    int n,
    const vector<int>& c,
    const vector<vector<int>>& edges
) {
    vector<vector<int>> adj(n + 1);

    for (const auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    Node* root = new Node(1, c[0], nullptr);

    vector<int> visited(n + 1, 0);
    visited[1] = 1;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();

        for (int v : adj[cur->id]) {
            if (visited[v])
                continue;

            visited[v] = 1;

            Node* child = new Node(v, c[v - 1], cur);
            cur->children.push_back(child);
            q.push(child);
        }
    }

    return root;
}

void computeSums(Node* node, unordered_map<long long, int>& freq) {
    node->sum = node->value;

    for (Node* child : node->children) {
        computeSums(child, freq);
        node->sum += child->sum;
    }

    freq[node->sum]++;
}

void searchTree(
    Node* node,
    long long total,
    long long& answer,
    vector<long long>& ancestors,
    const unordered_map<long long, int>& freq
) {
    ancestors.push_back(node->sum);

    if (total / 3.0 < node->sum && node->sum <= total / 2) {

        bool found1 = binary_search(
            ancestors.begin(),
            ancestors.end(),
            2 * node->sum,
            greater<long long>()
        );

        bool found2 = binary_search(
            ancestors.begin(),
            ancestors.end(),
            total - node->sum,
            greater<long long>()
        );

        auto it = freq.find(node->sum);
        bool repeated = (it != freq.end() && it->second > 1);

        if (found1 || found2 || repeated) {
            answer = min(answer, 3 * node->sum - total);
        }
    }
    else if (node->sum <= total / 3 &&
             (total - node->sum) % 2 == 0) {

        long long t = (total - node->sum) / 2;

        bool found1 = binary_search(
            ancestors.begin(),
            ancestors.end(),
            node->sum + t,
            greater<long long>()
        );

        bool found2 = binary_search(
            ancestors.begin(),
            ancestors.end(),
            t,
            greater<long long>()
        );

        auto it = freq.find(t);

        bool foundOutside =
            (it != freq.end()) &&
            (!found2 || it->second > 1);

        if (found1 || foundOutside) {
            answer = min(answer, t - node->sum);
        }
    }

    for (Node* child : node->children)
        searchTree(child, total, answer, ancestors, freq);

    ancestors.pop_back();
}

long balancedForest(vector<int> c, vector<vector<int>> edges) {
    using ll = long long;

    int n = c.size();

    if (n < 3)
        return -1;

    vector<vector<int>> graph(n);

    for (const auto &e : edges) {
        int u = e[0] - 1;
        int v = e[1] - 1;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    vector<map<ll, int>> cnt(n);
    vector<int> owner(n, 0);

    map<ll, int> all;

    ll total = 0;
    ll answer = -1;

    for (int x : c)
        total += x;

    auto update = [&](ll x) {
        if (x < 0)
            return;

        if (answer == -1 || x < answer)
            answer = x;
    };

    function<ll(int, int, bool)> dfs =
        [&](int v, int parent, bool check) -> ll {

        owner[v] = v;
        cnt[v].clear();

        ll sum = c[v];

        for (int u : graph[v]) {
            if (u == parent)
                continue;

            sum += dfs(u, v, check);

            // Small-to-large merging.
            if (cnt[owner[u]].size() > cnt[owner[v]].size())
                swap(owner[u], owner[v]);

            for (const auto &p : cnt[owner[u]])
                cnt[owner[v]][p.first] += p.second;
        }

        if (check) {
            // One cut creates two equal components.
            if (sum % 2 == 0 &&
                cnt[owner[v]].count(sum / 2)) {

                update(3 * sum / 2 - total);
            }

            // Two non-overlapping / nested subtree configurations.
            if (cnt[owner[v]].count(total - sum))
                update(2 * total - 3 * sum);

            if (cnt[owner[v]].count(2 * sum - total))
                update(2 * total - 3 * sum);
        }

        // Add current subtree after checking proper descendants.
        cnt[owner[v]][sum]++;

        if (check) {
            // Another subtree with the same sum exists outside this one.
            if (all[sum] > cnt[owner[v]][sum])
                update(3 * sum - total);

            // The complementary configuration.
            ll need = total - 2 * sum;

            if (all[need] > cnt[owner[v]][need])
                update(3 * sum - total);
        }

        return sum;
    };

    // First pass: calculate total sum and collect every subtree sum.
    total = dfs(0, -1, false);

    all = cnt[owner[0]];

    // Reset maps for the second pass.
    for (auto &mp : cnt)
        mp.clear();

    // Second pass: test every possible cut configuration.
    dfs(0, -1, true);

    return (long)answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int n;
        cin >> n;

        vector<int> c(n);

        for (int i = 0; i < n; i++)
            cin >> c[i];

        vector<vector<int>> edges(n - 1, vector<int>(2));

        for (int i = 0; i < n - 1; i++)
            cin >> edges[i][0] >> edges[i][1];


        long result = balancedForest(c, edges);

        cout << result << '\n';
    }

    return 0;
}
