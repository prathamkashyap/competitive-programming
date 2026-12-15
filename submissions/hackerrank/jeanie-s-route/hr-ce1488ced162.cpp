#include <bits/stdc++.h>
using namespace std;

using ll = long long;

long long jeanisRoute(vector<int> city, vector<vector<int>> roads) {
    int n = roads.size() + 1;

    if (city.size() <= 1) {
        return 0;
    }

    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> degree(n + 1, 0);
    vector<bool> required(n + 1, false);
    vector<bool> removed(n + 1, false);

    ll totalWeight = 0;

    for (int u : city) {
        required[u] = true;
    }

    for (auto& edge : roads) {
        int u = edge[0];
        int v = edge[1];
        int w = edge[2];

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});

        degree[u]++;
        degree[v]++;

        totalWeight += w;
    }

    queue<int> q;

    for (int i = 1; i <= n; i++) {
        if (degree[i] == 1 && !required[i]) {
            q.push(i);
            removed[i] = true;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (auto [v, w] : adj[u]) {
            if (removed[v]) {
                continue;
            }

            totalWeight -= w;
            degree[v]--;

            if (degree[v] == 1 && !required[v]) {
                removed[v] = true;
                q.push(v);
            }
        }
    }

    auto farthest = [&](int start) -> pair<int, ll> {
        vector<ll> dist(n + 1, -1);
        stack<int> st;

        st.push(start);
        dist[start] = 0;

        int farNode = start;
        ll maxDist = 0;

        while (!st.empty()) {
            int u = st.top();
            st.pop();

            if (dist[u] > maxDist) {
                maxDist = dist[u];
                farNode = u;
            }

            for (auto [v, w] : adj[u]) {
                if (!removed[v] && dist[v] == -1) {
                    dist[v] = dist[u] + w;
                    st.push(v);
                }
            }
        }

        return {farNode, maxDist};
    };

    int start = city[0];

    auto [u, firstDistance] = farthest(start);
    auto [v, diameter] = farthest(u);

    return 2LL * totalWeight - diameter;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> city(k);

    for (int i = 0; i < k; i++) {
        cin >> city[i];
    }

    vector<vector<int>> roads(n - 1, vector<int>(3));

    for (int i = 0; i < n - 1; i++) {
        cin >> roads[i][0] >> roads[i][1] >> roads[i][2];
    }

    cout << jeanisRoute(city, roads) << '\n';

    return 0;
}
