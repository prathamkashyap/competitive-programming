#include <bits/stdc++.h>
using namespace std;

using ll = long long;

class DSU {
    vector<int> parent, sz;

public:
    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    int size(int x) {
        return sz[find(x)];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll derangement[21] = {};
    derangement[0] = 1;
    derangement[1] = 0;

    for (int i = 2; i <= 20; i++) {
        derangement[i] = (i - 1LL) *
                         (derangement[i - 1] + derangement[i - 2]);
    }

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        DSU dsu(n);

        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            dsu.unite(u, v);
        }

        vector<ll> ans;

        for (int i = 1; i <= n; i++) {
            if (dsu.find(i) == i) {
                ans.push_back(derangement[dsu.size(i)]);
            }
        }

        sort(ans.rbegin(), ans.rend());

        cout << ans.size() << '\n';

        for (int i = 0; i < (int)ans.size(); i++) {
            if (i) cout << ' ';
            cout << ans[i];
        }

        cout << '\n';
    }

    return 0;
}
