#include <iostream>
#include <vector>
#include <tuple>
#include <utility>
#include <algorithm>
using namespace std;

pair<int, int> farthest(int s, const vector<vector<int>>& adj,
                        const vector<char>& good, vector<char>* seen) {
    vector<tuple<int, int, int>> st;
    st.emplace_back(s, -1, 0);

    if (seen)
        (*seen)[s] = 1;

    pair<int, int> ans = {s, 0};

    while (!st.empty()) {
        auto [u, p, d] = st.back();
        st.pop_back();

        if (d > ans.second)
            ans = {u, d};

        for (int v : adj[u]) {
            if (v == p || !good[v])
                continue;

            if (seen) {
                if ((*seen)[v])
                    continue;
                (*seen)[v] = 1;
            }

            st.emplace_back(v, u, d + 1);
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    vector<char> good(n);

    for (int &x : a)
        cin >> x;

    for (int i = 0; i < n; ++i)
        good[i] = (a[i] % k == 0);

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<char> seen(n, 0);
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        if (!good[i] || seen[i])
            continue;

        int u = farthest(i, adj, good, &seen).first;
        int d = farthest(u, adj, good, nullptr).second;

        ans = max(ans, d);
    }

    cout << ans << '\n';

    return 0;
}