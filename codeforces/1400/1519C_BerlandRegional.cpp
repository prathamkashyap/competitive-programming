#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> u(n);
    for (int i = 0; i < n; ++i) {
        cin >> u[i];
    }

    vector<vector<int>> groups(n + 1);
    for (int i = 0; i < n; ++i) {
        int s;
        cin >> s;
        groups[u[i]].push_back(s);
    }

    vector<long long> ans(n + 1, 0);
    vector<long long> pref;

    for (int id = 1; id <= n; ++id) {
        auto& g = groups[id];
        if (g.empty()) continue;

        sort(g.begin(), g.end(), greater<int>());

        int m = static_cast<int>(g.size());
        pref.resize(m + 1);
        pref[0] = 0;
        for (int i = 0; i < m; ++i) {
            pref[i + 1] = pref[i] + g[i];
        }

        // Only k <= m can form at least one team from this university.
        for (int k = 1; k <= m; ++k) {
            int take = m - (m % k);
            ans[k] += pref[take];
        }
    }

    for (int k = 1; k <= n; ++k) {
        cout << ans[k] << (k == n ? '\n' : ' ');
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
