#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

using ll = long long;

const ll INF = (1LL << 62);

struct Edge {
    int to, t, idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<Edge>> adj(n + 1);

    for (int i = 0; i < m; ++i) {
        int t;
        cin >> t;

        vector<int> a(t);

        for (int &x : a)
            cin >> x;

        for (int j = 0; j < t; ++j) {
            int u = a[j];
            int v = a[(j + 1) % t];

            adj[u].push_back({v, t, j});
        }
    }

    vector<ll> dist(n + 1, INF);

    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u])
            continue;

        for (const Edge &e : adj[u]) {
            ll t = e.t;
            ll rem = d % t;
            ll nd;

            if (rem <= e.idx)
                nd = (d / t) * t + e.idx + 1;
            else
                nd = (d / t + 1) * t + e.idx + 1;

            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                pq.push({nd, e.to});
            }
        }
    }

    for (int i = 2; i <= n; ++i) {
        if (i > 2)
            cout << ' ';

        cout << (dist[i] == INF ? -1 : dist[i]);
    }

    cout << '\n';

    return 0;
}