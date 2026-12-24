#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> deg(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        ++deg[u];
        ++deg[v];
    }

    int min_deg = n;
    int max_deg = 0;
    for (int i = 1; i <= n; ++i) {
        min_deg = min(min_deg, deg[i]);
        max_deg = max(max_deg, deg[i]);
    }

    if (min_deg == 0) {
        cout << "Brain Melt\n";
    } else if (m == n - 1 && max_deg == n - 1) {
        cout << "2\n";
    } else {
        cout << "Many\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }

    return 0;
}
