#include <iostream>
#include <vector>
#include <array>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    string s(n, ' ');
    for (char &c : s)
        cin >> c;

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);

    vector<int> st;
    st.push_back(1);
    parent[1] = -1;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        order.push_back(u);

        for (int v : adj[u]) {
            if (v == parent[u])
                continue;

            parent[v] = u;
            st.push_back(v);
        }
    }

    vector<array<int, 26>> cnt(n + 1);

    for (int i = 1; i <= n; ++i)
        cnt[i].fill(0);

    for (int u = 1; u <= n; ++u)
        cnt[u][s[u - 1] - 'a']++;

    for (int i = n - 1; i > 0; --i) {
        int u = order[i];
        int p = parent[u];

        for (int c = 0; c < 26; ++c)
            cnt[p][c] += cnt[u][c];
    }

    while (q--) {
        int x;
        string t;

        cin >> x >> t;

        array<int, 26> need{};
        need.fill(0);

        for (char c : t)
            need[c - 'a']++;

        int ans = 0;

        for (int c = 0; c < 26; ++c)
            ans += max(0, need[c] - cnt[x][c]);

        cout << ans << '\n';
    }

    return 0;
}