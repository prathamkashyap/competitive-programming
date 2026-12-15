#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;
const int MAXN = 10000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute factorials modulo MOD.
    vector<ll> fact(MAXN + 1, 1);

    for (int i = 1; i <= MAXN; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<vector<int>> adj(N);

        for (int i = 0; i < N - 1; ++i) {
            int u, v;
            cin >> u >> v;

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> isLeaf(N, false);
        int coreNodes = N;

        // A leaf is a vertex with exactly one neighbor.
        for (int i = 0; i < N; ++i) {
            if (adj[i].size() == 1) {
                isLeaf[i] = true;
                --coreNodes;
            }
        }

        ll ans = 1;
        bool possible = true;

        for (int u = 0; u < N; ++u) {
            if (isLeaf[u]) {
                continue;
            }

            int coreNeighbors = 0;
            int leafNeighbors = 0;

            for (int v : adj[u]) {
                if (isLeaf[v]) {
                    ++leafNeighbors;
                } else {
                    ++coreNeighbors;
                }
            }

            // A branching core node makes a valid tour impossible.
            if (coreNeighbors > 2) {
                possible = false;
                break;
            }

            // The leaf neighbors can be arranged in any order.
            ans = ans * fact[leafNeighbors] % MOD;
        }

        if (!possible) {
            cout << 0 << '\n';
        } else if (coreNodes == 1) {
            cout << ans << '\n';
        } else {
            // Two orientations when the remaining core is a path
            // containing more than one vertex.
            cout << ans * 2 % MOD << '\n';
        }
    }

    return 0;
}
