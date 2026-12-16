#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = 1000000000000000001LL;

ll capAdd(ll a, ll b) {
    return (ll)min((__int128)INF, (__int128)a + b);
}

ll capMul(ll a, ll b) {
    return (ll)min((__int128)INF, (__int128)a * b);
}

void solve() {
    int n, m;
    ll k;
    cin >> n >> m >> k;

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        char c;
        cin >> u >> v >> c;

        int w = c - 'a';

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> dist(n + 1, -1);
    vector<int> order;
    queue<int> q;

    dist[n] = 0;
    q.push(n);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (auto [v, c] : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    if (dist[1] == -1) {
        cout << -1 << '\n';
        return;
    }

    vector<ll> dp(n + 1, 0);
    dp[n] = 1;

    for (int u : order) {
        for (auto [v, c] : adj[u]) {
            if (dist[v] == dist[u] + 1) {
                dp[v] = capAdd(dp[v], dp[u]);
            }
        }
    }

    if (dp[1] < k) {
        cout << -1 << '\n';
        return;
    }

    vector<ll> ways(n + 1, 0);
    vector<ll> nextWays(n + 1, 0);

    vector<int> current, next;

    current.push_back(1);
    ways[1] = 1;

    string ans;
    ans.reserve(dist[1]);

    for (int step = dist[1]; step > 0; step--) {
        array<ll, 26> count{};

        for (int u : current) {
            for (auto [v, c] : adj[u]) {
                if (dist[v] != dist[u] - 1) {
                    continue;
                }

                ll paths = capMul(ways[u], dp[v]);
                count[c] = capAdd(count[c], paths);
            }
        }

        int chosen = -1;

        for (int c = 0; c < 26; c++) {
            if (k > count[c]) {
                k -= count[c];
            } else {
                chosen = c;
                break;
            }
        }

        if (chosen == -1) {
            cout << -1 << '\n';
            return;
        }

        ans.push_back(char('a' + chosen));

        next.clear();

        for (int u : current) {
            for (auto [v, c] : adj[u]) {
                if (c != chosen || dist[v] != dist[u] - 1) {
                    continue;
                }

                if (nextWays[v] == 0) {
                    next.push_back(v);
                }

                nextWays[v] = capAdd(nextWays[v], ways[u]);
            }
        }

        for (int u : current) {
            ways[u] = 0;
        }

        current.swap(next);

        for (int u : current) {
            ways[u] = nextWays[u];
            nextWays[u] = 0;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}