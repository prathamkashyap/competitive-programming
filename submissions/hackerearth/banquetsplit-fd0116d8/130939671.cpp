#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
using ll = long long;

const int LOG = 18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<vector<int>> g(n + 1);

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;

            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> dep(n + 1);
        vector<int> col(n + 1, -1);
        vector<vector<int>> up(n + 1, vector<int>(LOG));

        queue<int> q;

        col[1] = 0;
        dep[1] = 0;
        up[1][0] = 1;
        q.push(1);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : g[u]) {
                if (col[v] != -1)
                    continue;

                col[v] = col[u] ^ 1;
                dep[v] = dep[u] + 1;
                up[v][0] = u;

                q.push(v);
            }
        }

        for (int j = 1; j < LOG; j++) {
            for (int i = 1; i <= n; i++) {
                up[i][j] = up[up[i][j - 1]][j - 1];
            }
        }

        auto lca = [&](int u, int v) {
            if (dep[u] < dep[v])
                swap(u, v);

            int d = dep[u] - dep[v];

            for (int j = 0; j < LOG; j++) {
                if (d & (1 << j))
                    u = up[u][j];
            }

            if (u == v)
                return u;

            for (int j = LOG - 1; j >= 0; j--) {
                if (up[u][j] != up[v][j]) {
                    u = up[u][j];
                    v = up[v][j];
                }
            }

            return up[u][0];
        };

        int qn;
        cin >> qn;

        while (qn--) {
            int u, v;
            cin >> u >> v;

            if (col[u] != col[v]) {
                cout << "Yes\n";
            } else {
                int w = lca(u, v);
                ll d = dep[u] + dep[v] - 2LL * dep[w];

                cout << "No\n";
                cout << 1 << ' ' << d + 1 << '\n';
            }
        }
    }

    return 0;
}