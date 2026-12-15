#include <bits/stdc++.h>
using namespace std;

int evenForest(int t_nodes, int t_edges, vector<int> t_from, vector<int> t_to) {
    vector<vector<int>> adj(t_nodes + 1);

    for (int i = 0; i < t_edges; i++) {
        int u = t_from[i];
        int v = t_to[i];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(t_nodes + 1, -1);
    vector<int> order;

    queue<int> q;
    q.push(1);
    parent[1] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (int v : adj[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> subtree(t_nodes + 1, 1);
    int ans = 0;

    for (int i = (int)order.size() - 1; i > 0; i--) {
        int u = order[i];

        if (subtree[u] % 2 == 0) {
            ans++;
        } else {
            subtree[parent[u]] += subtree[u];
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t_nodes, t_edges;
    cin >> t_nodes >> t_edges;

    vector<int> t_from(t_edges);
    vector<int> t_to(t_edges);

    for (int i = 0; i < t_edges; i++) {
        cin >> t_from[i] >> t_to[i];
    }

    cout << evenForest(t_nodes, t_edges, t_from, t_to) << '\n';

    return 0;
}
