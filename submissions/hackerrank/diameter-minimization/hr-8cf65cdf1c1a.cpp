#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n, vector<int>(m));

    for (int u = 0; u < n; u++) {
        for (int j = 0; j < m; j++) {
            graph[u][j] = (1LL * u * m + j) % n;
        }
    }

    int diameter = 0;
    vector<int> dist(n), q(n);

    for (int s = 0; s < n; s++) {
        fill(dist.begin(), dist.end(), -1);

        int head = 0, tail = 0;
        q[tail++] = s;
        dist[s] = 0;

        while (head < tail && tail < n) {
            int u = q[head++];

            for (int v : graph[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    diameter = max(diameter, dist[v]);
                    q[tail++] = v;
                }
            }
        }
    }

    cout << diameter << '\n';

    for (int u = 0; u < n; u++) {
        for (int j = 0; j < m; j++) {
            if (j) cout << ' ';
            cout << graph[u][j];
        }

        cout << '\n';
    }

    return 0;
}
