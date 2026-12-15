#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> par(n + 1, 0), order;
    vector<vector<int>> children(n + 1);

    order.reserve(n);
    order.push_back(1);
    par[1] = -1;

    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];

        for (int v : adj[u]) {
            if (v == par[u])
                continue;

            par[v] = u;
            children[u].push_back(v);
            order.push_back(v);
        }
    }

    vector<int> cnt(n + 1);

    for (int u = 1; u <= n; ++u)
        cnt[u] = children[u].size();

    vector<vector<int>> dp(n + 1);

    for (int u = 1; u <= n; ++u)
        dp[u].assign(cnt[u] + 1, 0);

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];

        vector<vector<int>> vals(cnt[u] + 1);

        for (int v : children[u]) {
            int lim = min(cnt[u], cnt[v]);

            for (int x = 1; x <= lim; ++x)
                vals[x].push_back(dp[v][x]);
        }

        for (int x = 1; x <= cnt[u]; ++x) {
            sort(vals[x].rbegin(), vals[x].rend());

            dp[u][x] = 1;

            int k = min(x, (int)vals[x].size());

            for (int j = 0; j < k; ++j)
                dp[u][x] += vals[x][j];
        }
    }

    for (int x = 1; x <= n; ++x) {
        int keep = 1;

        if (x <= cnt[1])
            keep += x * dp[1][x];

        cout << n - keep << '\n';
    }

    return 0;
}