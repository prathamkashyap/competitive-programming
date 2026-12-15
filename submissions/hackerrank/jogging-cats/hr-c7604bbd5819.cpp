#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>

using namespace std;

using ll = long long;
using ull = uint32_t;

const int K = 150;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    vector<int> degree(n, 0);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);

        ++degree[u];
        ++degree[v];
    }

    vector<ull> pairs;
    pairs.reserve(static_cast<size_t>(m) * K);

    for (int u = 0; u < n; ++u) {
        if (degree[u] > K) {
            continue;
        }

        const vector<int>& neighbors = adj[u];

        for (int i = 0; i < degree[u]; ++i) {
            for (int j = i + 1; j < degree[u]; ++j) {
                int a = min(neighbors[i], neighbors[j]);
                int b = max(neighbors[i], neighbors[j]);

                pairs.push_back(
                    static_cast<ull>(a) * n + b
                );
            }
        }
    }

    sort(pairs.begin(), pairs.end());

    ll answer = 0;

    for (size_t i = 0; i < pairs.size();) {
        size_t j = i + 1;

        while (j < pairs.size() && pairs[j] == pairs[i]) {
            ++j;
        }

        ll count = static_cast<ll>(j - i);
        answer += count * (count - 1) / 2;

        i = j;
    }

    vector<int> mark(n, 0);

    for (int u = 0; u < n; ++u) {
        if (degree[u] <= K) {
            continue;
        }

        for (int v : adj[u]) {
            mark[v] = u + 1;
        }

        for (int v = 0; v < n; ++v) {
            if (degree[v] > K && v <= u) {
                continue;
            }

            int common = 0;

            for (int w : adj[v]) {
                if (mark[w] == u + 1) {
                    ++common;
                }
            }

            answer += static_cast<ll>(common) * (common - 1) / 2;
        }
    }

    cout << answer / 2 << '\n';

    return 0;
}
