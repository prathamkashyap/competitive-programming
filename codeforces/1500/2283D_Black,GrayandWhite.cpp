#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

bool makesMissingGray(int k, int missing, int n, const vector<vector<int>>& adj,
                      vector<int>& comp, vector<int>& st) {
    if (adj[missing].size() < 2) {
        return false;
    }

    comp.assign(n + 1, 0);
    int cid = 0;

    // Label each connected component of T \ {missing}
    for (int start : adj[missing]) {
        ++cid;
        comp[start] = cid;
        st.push_back(start);

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (v != missing && comp[v] == 0) {
                    comp[v] = cid;
                    st.push_back(v);
                }
            }
        }
    }

    // Check if any valid pair (i, k - i) connects two different components around missing
    int lo = max(1, k - n);
    for (int i = lo; i < k - i; ++i) {
        if (comp[i] != comp[k - i]) {
            return true;
        }
    }

    return false;
}

void solve() {
    int n;
    cin >> n;

    if (n % 2 == 0) {
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
        }
        cout << (n + 1) << '\n';
        return;
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> comp;
    comp.reserve(n + 1);
    vector<int> st;
    st.reserve(n);

    const pair<int, int> candidates[3] = {
        {n, n},
        {n + 1, (n + 1) / 2},
        {n + 2, 1},
    };

    for (const auto& [k, missing] : candidates) {
        if (makesMissingGray(k, missing, n, adj, comp, st)) {
            cout << k << '\n';
            return;
        }
    }

    cout << n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
