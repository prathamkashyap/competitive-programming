#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdint>

using namespace std;

using ll = long long;

vector<uint32_t> adj(26);

void bronKerbosch(uint32_t r, uint32_t p, uint32_t x,
                  vector<uint32_t>& cliques) {
    if (p == 0 && x == 0) {
        cliques.push_back(r);
        return;
    }

    // Choose a pivot.
    uint32_t all = p | x;
    int u = __builtin_ctz(all);

    uint32_t cand = p & ~adj[u];

    while (cand) {
        uint32_t bit = cand & -cand;
        int v = __builtin_ctz(bit);

        bronKerbosch(
            r | bit,
            p & adj[v],
            x & adj[v],
            cliques
        );

        p &= ~bit;
        cand &= ~bit;
        x |= bit;
    }
}

int dist(int a, int b) {
    int d = abs(a - b);
    return min(d, 26 - d);
}

ll solve(const string& a, const string& b, int k) {
    // If K >= 13, maximum cyclic distance is 13.
    // Therefore every pair of letters already satisfies the condition.
    if (k >= 13)
        return 0;

    int freq[26] = {};

    for (char c : a)
        ++freq[c - 'a'];

    for (char c : b)
        ++freq[c - 'a'];

    // Build graph.
    for (int i = 0; i < 26; ++i) {
        adj[i] = 0;

        for (int j = 0; j < 26; ++j) {
            if (i != j && dist(i, j) <= k)
                adj[i] |= (1u << j);
        }
    }

    // Find all maximal cliques.
    vector<uint32_t> cliques;

    uint32_t all = (1u << 26) - 1;
    bronKerbosch(0, all, 0, cliques);

    ll ans = (1LL << 60);

    for (uint32_t mask : cliques) {
        ll cur = 0;

        for (int c = 0; c < 26; ++c) {
            if (freq[c] == 0)
                continue;

            int best = 100;

            for (int x = 0; x < 26; ++x) {
                if (mask & (1u << x))
                    best = min(best, dist(c, x));
            }

            cur += 1LL * freq[c] * best;
        }

        ans = min(ans, cur);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string a, b;
        int k;

        cin >> a >> b >> k;

        cout << solve(a, b, k) << '\n';
    }

    return 0;
}