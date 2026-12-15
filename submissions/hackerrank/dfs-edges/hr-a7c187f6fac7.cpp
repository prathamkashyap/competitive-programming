#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long t, b, f, c;
    cin >> t >> b >> f >> c;

    int n = t + 1;

    long long required = max(b, f + t);
    long long maximum = 1LL * n * (n - 1) / 2 - c;

    if (required > maximum) {
        cout << -1 << '\n';
        return 0;
    }

    vector<vector<int>> adj(n + 1);
    vector<int> depth(n + 1, 0);
    vector<int> st;

    st.push_back(1);

    long long remaining = required;

    for (int v = 2; v <= n; v++) {
        int d = min(remaining - (n - v), (long long)st.size());

        while ((int)st.size() > d) {
            st.pop_back();
        }

        adj[st.back()].push_back(v);
        depth[v] = d;

        st.push_back(v);
        remaining -= d;
    }

    st.clear();

    vector<int> finished;

    for (int v = 1; v <= n; v++) {
        while ((int)st.size() > depth[v]) {
            finished.push_back(st.back());
            st.pop_back();
        }

        for (int i = 0; i < (int)st.size() && b > 0; i++) {
            adj[v].push_back(st[i]);
            b--;
        }

        for (int i = 0; i + 1 < (int)st.size() && f > 0; i++) {
            adj[st[i]].push_back(v);
            f--;
        }

        for (int i = 0; i < (int)finished.size() && c > 0; i++) {
            adj[v].push_back(finished[i]);
            c--;
        }

        st.push_back(v);
    }

    if (b || f || c) {
        cout << -1 << '\n';
        return 0;
    }

    cout << n << '\n';

    for (int i = 1; i <= n; i++) {
        cout << adj[i].size();

        for (int v : adj[i]) {
            cout << ' ' << v;
        }

        cout << '\n';
    }

    return 0;
}
