#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void solve() {
    int n, m;
    cin >> n;

    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    cin >> m;

    vector<vector<int>> p(n);

    for (int i = 0; i < n; ++i) {
        int x = a[i];

        for (int d = 2; d * d <= x; ++d) {
            if (x % d == 0) {
                p[i].push_back(d);

                while (x % d == 0)
                    x /= d;
            }
        }

        if (x > 1)
            p[i].push_back(x);
    }

    vector<vector<int>> dist(n, vector<int>(2, -1));
    queue<pair<int, int>> q;

    dist[0][0] = 0;
    q.push({0, 0});

    while (!q.empty()) {
        auto [u, par] = q.front();
        q.pop();

        for (int d : p[u]) {
            int v1 = u + d;
            int v2 = u - d;
            int np = par ^ 1;

            if (v1 < n && dist[v1][np] == -1) {
                dist[v1][np] = dist[u][par] + 1;
                q.push({v1, np});
            }

            if (v2 >= 0 && dist[v2][np] == -1) {
                dist[v2][np] = dist[u][par] + 1;
                q.push({v2, np});
            }
        }
    }

    if (dist[n - 1][m & 1] != -1 && dist[n - 1][m & 1] <= m)
        cout << "YES\n";
    else
        cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}