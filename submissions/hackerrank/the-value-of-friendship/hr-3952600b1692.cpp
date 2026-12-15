#include <bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, sz;

public:
    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return;
        }

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<int> getSizes(int n) {
        vector<int> sizes;

        for (int i = 1; i <= n; i++) {
            if (find(i) == i && sz[i] > 1) {
                sizes.push_back(sz[i]);
            }
        }

        return sizes;
    }
};

long long valueOfFriendsship(int n, vector<vector<int>> friendships) {
    int m = friendships.size();

    DSU dsu(n);

    for (auto& edge : friendships) {
        dsu.unite(edge[0], edge[1]);
    }

    vector<int> sizes = dsu.getSizes(n);

    sort(sizes.rbegin(), sizes.rend());

    long long ans = 0;
    long long currentValue = 0;
    long long usedEdges = 0;

    for (int size : sizes) {
        for (long long i = 2; i <= size; i++) {
            currentValue += 2LL * (i - 1);
            ans += currentValue;
            usedEdges++;
        }
    }

    long long remainingEdges = m - usedEdges;

    ans += remainingEdges * currentValue;

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int n, m;
        cin >> n >> m;

        vector<vector<int>> friendships(m, vector<int>(2));

        for (int i = 0; i < m; i++) {
            cin >> friendships[i][0] >> friendships[i][1];
        }

        cout << valueOfFriendsship(n, friendships) << '\n';
    }

    return 0;
}
