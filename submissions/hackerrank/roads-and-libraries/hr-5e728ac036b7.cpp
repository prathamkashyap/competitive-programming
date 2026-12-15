#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

using ll = long long;

class DSU {
private:
    vector<int> parent, sz;

public:
    explicit DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    bool unite(int u, int v) {
        u = find(u);
        v = find(v);

        if (u == v) {
            return false;
        }

        if (sz[u] < sz[v]) {
            swap(u, v);
        }

        parent[v] = u;
        sz[u] += sz[v];

        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int n, m;
        ll c_lib, c_road;

        cin >> n >> m >> c_lib >> c_road;

        if (c_lib <= c_road) {
            cout << (ll)n * c_lib << '\n';

            // Consume the remaining input edges.
            for (int i = 0; i < m; ++i) {
                int u, v;
                cin >> u >> v;
            }

            continue;
        }

        DSU dsu(n);

        int components = n;

        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;

            if (dsu.unite(u, v)) {
                --components;
            }
        }

        ll answer = (ll)components * c_lib
                  + (ll)(n - components) * c_road;

        cout << answer << '\n';
    }

    return 0;
}
