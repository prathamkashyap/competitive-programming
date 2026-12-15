#include <iostream>
#include <vector>
#include <unordered_map>
#include <utility>
#include <cstdint>
#include <random>
#include <chrono>

using namespace std;

using ull = uint64_t;
using Signature = pair<ull, ull>;

struct Edge {
    int to;
    long long weight;
};

ull splitmix64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct SignatureHash {
    size_t operator()(const Signature& s) const {
        return splitmix64(s.first) ^
               (splitmix64(s.second) + 0x9e3779b97f4a7c15ULL);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    mt19937_64 rng(
        chrono::steady_clock::now().time_since_epoch().count()
    );

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<vector<Edge>> adj(n + 1);

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            long long w;
            cin >> u >> v >> w;

            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        unordered_map<long long, Signature> weightHash;
        weightHash.reserve(2 * n);

        auto getHash = [&](long long w) -> Signature {
            auto it = weightHash.find(w);

            if (it != weightHash.end())
                return it->second;

            Signature s = {rng(), rng()};

            if (s.first == 0 && s.second == 0)
                s.second = 1;

            weightHash.emplace(w, s);
            return s;
        };

        vector<int> parent(n + 1, -1);
        vector<Signature> signature(n + 1, {0, 0});
        vector<int> order;
        order.reserve(n);

        parent[1] = 0;
        order.push_back(1);

        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];

            for (const Edge& e : adj[u]) {
                int v = e.to;

                if (v == parent[u])
                    continue;

                parent[v] = u;

                Signature h = getHash(e.weight);

                signature[v] = {
                    signature[u].first ^ h.first,
                    signature[u].second ^ h.second
                };

                order.push_back(v);
            }
        }

        unordered_map<Signature, long long, SignatureHash> frequency;
        frequency.reserve(2 * n);

        long long losingPairs = 0;

        for (int u = 1; u <= n; u++) {
            long long& count = frequency[signature[u]];
            losingPairs += count;
            count++;
        }

        long long totalPairs = 1LL * n * (n - 1) / 2;

        cout << totalPairs - losingPairs << '\n';
    }

    return 0;
}
