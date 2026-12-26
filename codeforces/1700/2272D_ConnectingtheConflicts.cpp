#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int k;
    cin >> k;

    int hub_tree = 1;
    int hub_node = 1;
    bool found = false;

    for (int i = 1; i <= k; ++i) {
        int n;
        cin >> n;

        if (!found && n >= 2) {
            vector<int> deg(n + 1, 0), nbr(n + 1, 0);
            for (int e = 0; e < n - 1; ++e) {
                int u, v;
                cin >> u >> v;
                ++deg[u];
                ++deg[v];
                nbr[u] = v;
                nbr[v] = u;
            }
            for (int u = 1; u <= n; ++u) {
                if (deg[u] == 1) {
                    hub_tree = i;
                    hub_node = nbr[u];
                    found = true;
                    break;
                }
            }
        } else {
            for (int e = 0; e < n - 1; ++e) {
                int u, v;
                cin >> u >> v;
            }
        }
    }

    for (int i = 1; i <= k; ++i) {
        if (i == hub_tree) continue;
        cout << hub_tree << ' ' << hub_node << ' ' << i << " 1\n";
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
