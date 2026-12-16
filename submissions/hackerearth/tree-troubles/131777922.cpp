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

    vector<int> cur(n + 1), fin(n + 1);

    for (int i = 1; i <= n; ++i)
        cin >> cur[i];

    for (int i = 1; i <= n; ++i)
        cin >> fin[i];

    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);

    vector<int> st;
    st.push_back(1);
    parent[1] = -1;

    while (!st.empty()) {
        int v = st.back();
        st.pop_back();

        order.push_back(v);

        for (int u : adj[v]) {
            if (u == parent[v])
                continue;

            parent[u] = v;
            st.push_back(u);
        }
    }

    vector<int> dp0(n + 1), dp1(n + 1);

    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        int d = cur[v] ^ fin[v];

        int s0 = 0;
        int s1 = 0;

        for (int u : adj[v]) {
            if (parent[u] != v)
                continue;

            s0 += dp0[u];
            s1 += dp1[u];
        }

        dp0[v] = min(
            s0 + d,
            s1 + 1 + (d ^ 1)
        );

        dp1[v] = min(
            s1 + (d ^ 1),
            s0 + 1 + d
        );
    }

    cout << dp0[1] << '\n';

    return 0;
}