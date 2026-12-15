#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, ll>>> adj(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (auto [v, w] : adj[u]) {
            if (v == parent[u]) continue;

            parent[v] = u;
            order.push_back(v);
        }
    }

    const ll INF = LLONG_MAX / 4;

    vector<vector<ll>> dp(n + 1, vector<ll>(m + 1, 0));
    vector<int> sz(n + 1, 1);

    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];

        for (auto [v, w] : adj[u]) {
            if (parent[v] != u) continue;

            vector<ll> next(m + 1, INF);

            int limitU = min(m, sz[u]);
            int limitV = min(m, sz[v]);

            for (int i = 0; i <= limitU; i++) {
                next[i] = min(next[i], dp[u][i] + dp[v][0] + 2 * w);

                for (int j = 1; j <= limitV && i + j <= m; j++) {
                    next[i + j] = min(
                        next[i + j],
                        dp[u][i] + dp[v][j] + j * w
                    );
                }
            }

            sz[u] = min(m, sz[u] + sz[v]);
            dp[u].swap(next);
        }
    }

    ll ans = INF;

    for (int i = 1; i <= min(m, sz[1]); i++) {
        ans = min(ans, dp[1][i]);
    }

    cout << ans << '\n';

    return 0;
}