
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

struct DSU {
    vector<int> parent, sz, machines;

    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);
        machines.assign(n, 0);

        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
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

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
        machines[a] += machines[b];
    }
};

int minTime(vector<vector<int>> roads, vector<int> machine) {
    int n = (int)roads.size() + 1;

    DSU dsu(n);

    // Mark cities containing machines.
    for (int city : machine) {
        dsu.machines[city] = 1;
    }

    // Process the most expensive roads first.
    sort(roads.begin(), roads.end(),
         [](const vector<int>& a, const vector<int>& b) {
             return a[2] > b[2];
         });

    ll totalCost = 0;

    for (const auto& road : roads) {
        int u = road[0];
        int v = road[1];
        int cost = road[2];

        int rootU = dsu.find(u);
        int rootV = dsu.find(v);

        if (dsu.machines[rootU] > 0 &&
            dsu.machines[rootV] > 0) {
            // Joining these components would connect
            // two machine cities, so destroy this road.
            totalCost += cost;
        } else {
            // Safe to keep this road.
            dsu.unite(rootU, rootV);
        }
    }

    return (int)totalCost;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<vector<int>> roads(n - 1, vector<int>(3));

    for (int i = 0; i < n - 1; ++i) {
        cin >> roads[i][0]
            >> roads[i][1]
            >> roads[i][2];
    }

    vector<int> machines(k);

    for (int i = 0; i < k; ++i) {
        cin >> machines[i];
    }

    cout << minTime(roads, machines) << '\n';

    return 0;
}
