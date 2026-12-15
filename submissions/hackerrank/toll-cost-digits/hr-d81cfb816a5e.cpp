#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        w %= 10;

        adj[u].push_back({v, w});
        adj[v].push_back({u, (10 - w) % 10});
    }

    vector<int> dist(n + 1, -1);
    vector<ll> ans(10, 0);

    for (int start = 1; start <= n; start++) {
        if (dist[start] != -1) {
            continue;
        }

        queue<int> q;
        vector<int> component;

        int g = 10;

        dist[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            component.push_back(u);

            for (auto [v, w] : adj[u]) {
                int nextDist = (dist[u] + w) % 10;

                if (dist[v] == -1) {
                    dist[v] = nextDist;
                    q.push(v);
                } else {
                    int difference = (nextDist - dist[v] + 10) % 10;
                    g = gcd(g, difference);
                }
            }
        }

        vector<ll> freq(g, 0);

        for (int u : component) {
            freq[dist[u] % g]++;
        }

        ll total = component.size();

        for (int d = 0; d < 10; d++) {
            int rem = d % g;

            ll count = 0;

            for (int r = 0; r < g; r++) {
                int target = (r + rem) % g;
                count += freq[r] * freq[target];
            }

            if (rem == 0) {
                count -= total;
            }

            ans[d] += count;
        }
    }

    for (int d = 0; d < 10; d++) {
        cout << ans[d] << '\n';
    }

    return 0;
}
