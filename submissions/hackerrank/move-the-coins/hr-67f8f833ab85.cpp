#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> coins(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> coins[i];

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, 0);
    vector<int> depth(n + 1, 0);
    vector<int> tin(n + 1), tout(n + 1);
    vector<long long> evenSub(n + 1, 0);
    vector<long long> oddSub(n + 1, 0);

    int timer = 0;

    struct State {
        int u, p, phase;
    };

    vector<State> st;
    st.push_back({1, 0, 0});

    while (!st.empty()) {
        State &cur = st.back();
        int u = cur.u;
        int p = cur.p;

        if (cur.phase == 0) {
            tin[u] = ++timer;
            parent[u] = p;

            if (depth[u] % 2 == 0)
                evenSub[u] = coins[u];
            else
                oddSub[u] = coins[u];

            cur.phase = 1;

            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int v = adj[u][i];

                if (v == p)
                    continue;

                depth[v] = depth[u] + 1;
                st.push_back({v, u, 0});
            }
        } else {
            for (int v : adj[u]) {
                if (parent[v] == u) {
                    evenSub[u] ^= evenSub[v];
                    oddSub[u] ^= oddSub[v];
                }
            }

            tout[u] = timer;
            st.pop_back();
        }
    }

    long long total = oddSub[1];

    int q;
    cin >> q;

    while (q--) {
        int u, v;
        cin >> u >> v;

        if (tin[u] <= tin[v] && tin[v] <= tout[u]) {
            cout << "INVALID\n";
            continue;
        }

        long long ans = total;

        if (depth[u] % 2 == 0)
            ans ^= evenSub[u];
        else
            ans ^= oddSub[u];

        if ((depth[v] + 1) % 2 == 0)
            ans ^= evenSub[u];
        else
            ans ^= oddSub[u];

        cout << (ans ? "YES\n" : "NO\n");
    }

    return 0;
}
