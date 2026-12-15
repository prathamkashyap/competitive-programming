
#include <iostream>
#include <vector>
#include <array>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);

    for (int &x : a)
        cin >> x;

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    array<int, 20> total{};
    vector<array<int, 20>> cnt(n);

    for (auto &x : cnt)
        x.fill(0);

    for (int i = 0; i < n; i++) {
        for (int b = 0; b < 20; b++) {
            if (a[i] & (1 << b)) {
                cnt[i][b]++;
                total[b]++;
            }
        }
    }

    vector<int> par(n, -1), order;
    order.reserve(n);

    par[0] = 0;
    order.push_back(0);

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (int v : adj[u]) {
            if (v == par[u])
                continue;

            par[v] = u;
            order.push_back(v);
        }
    }

    for (int i = n - 1; i > 0; i--) {
        int u = order[i];
        int p = par[u];

        for (int b = 0; b < 20; b++)
            cnt[p][b] += cnt[u][b];
    }

    int ans = 0;

    for (int i = 1; i < n; i++) {
        int u = order[i];
        int x = 0, y = 0;

        for (int b = 0; b < 20; b++) {
            if (cnt[u][b] > 0)
                x |= (1 << b);

            if (total[b] - cnt[u][b] > 0)
                y |= (1 << b);
        }

        if (x == y)
            ans++;
    }

    cout << ans << '\n';

    return 0;
}
