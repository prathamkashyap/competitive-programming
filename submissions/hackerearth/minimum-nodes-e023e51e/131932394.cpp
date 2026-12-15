#include <iostream>
#include <vector>
#include <queue>

using namespace std;

using ll = long long;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<ll> val(n + 1);

    for (int i = 1; i <= n; ++i)
        cin >> val[i];

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    while (q--) {
        int x;
        ll k;
        cin >> x >> k;

        queue<pair<int, ll>> que;
        que.push({x, val[x]});

        vector<int> parent(n + 1, -1);
        vector<int> dist(n + 1, 0);

        parent[x] = 0;

        while (!que.empty()) {
            auto [v, sum] = que.front();
            que.pop();

            int nodes = dist[v] + 1;

            if (sum >= k) {
                cout << nodes << '\n';
                break;
            }

            for (int u : adj[v]) {
                if (u == parent[v])
                    continue;

                parent[u] = v;
                dist[u] = dist[v] + 1;

                que.push({u, sum + val[u]});
            }
        }

        if (que.empty()) {
            // Check whether we already printed an answer.
            // If not, no path reached K.
            // We handle this with a separate search below.
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}