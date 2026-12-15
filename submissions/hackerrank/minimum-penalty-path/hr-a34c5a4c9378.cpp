#include <bits/stdc++.h>
using namespace std;

int beautifulPath(vector<vector<int>> edges, int A, int B) {
    int n = max(A, B);

    for (auto& edge : edges) {
        n = max(n, max(edge[0], edge[1]));
    }

    vector<vector<pair<int, int>>> adj(n + 1);

    for (auto& edge : edges) {
        int u = edge[0];
        int v = edge[1];
        int w = edge[2];

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    auto canReach = [&](int mask) -> bool {
        vector<bool> visited(n + 1, false);
        queue<int> q;

        q.push(A);
        visited[A] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (u == B) {
                return true;
            }

            for (auto [v, w] : adj[u]) {
                if (!visited[v] && (w & mask) == w) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        return false;
    };

    int ans = INT_MAX;

    if (!canReach(ans)) {
        return -1;
    }

    for (int bit = 30; bit >= 0; bit--) {
        int candidate = ans & ~(1 << bit);

        if (canReach(candidate)) {
            ans = candidate;
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> edges(m, vector<int>(3));

    for (int i = 0; i < m; i++) {
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
    }

    int A, B;
    cin >> A >> B;

    cout << beautifulPath(edges, A, B) << '\n';

    return 0;
}
