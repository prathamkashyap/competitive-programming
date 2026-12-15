#include <iostream>
#include <vector>
#include <stack>

using namespace std;

using ll = long long;

struct State {
    int v;
    int p;
    int cnt;
    ll sum;
};

void solve() {
    int n, q;
    cin >> n >> q;

    vector<ll> val(n + 1);

    for (int i = 1; i <= n; ++i)
        cin >> val[i];

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    while (q--) {
        int x;
        ll k;
        cin >> x >> k;

        int ans = n + 1;

        stack<State> st;
        st.push({x, 0, 1, val[x]});

        while (!st.empty()) {
            State cur = st.top();
            st.pop();

            if (cur.sum >= k) {
                ans = min(ans, cur.cnt);
                continue;
            }

            for (int u : adj[cur.v]) {
                if (u == cur.p)
                    continue;

                st.push({
                    u,
                    cur.v,
                    cur.cnt + 1,
                    cur.sum + val[u]
                });
            }
        }

        if (ans == n + 1)
            cout << -1 << '\n';
        else
            cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}