#include <algorithm>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

struct BattleKey {
    int x;
    int y;
    int vx;
    int vy;

    bool operator==(const BattleKey& other) const {
        return x == other.x && y == other.y && vx == other.vx && vy == other.vy;
    }
};

struct BattleKeyHash {
    size_t operator()(const BattleKey& k) const {
        uint64_t h = static_cast<uint64_t>(k.x);
        h = h * 1315423911ULL + static_cast<uint64_t>(k.y);
        h = h * 1315423911ULL + static_cast<uint64_t>(k.vx);
        h = h * 1315423911ULL + static_cast<uint64_t>(k.vy);
        h ^= (h >> 33);
        h *= 0xff51afd7ed558ccdULL;
        h ^= (h >> 33);
        return static_cast<size_t>(h);
    }
};

int simulateBattle(
    int x,
    int y,
    const vector<vector<int>>& teams,
    const vector<vector<int>>& first_occ
) {
    if (teams[y].empty()) return x;
    if (teams[x].empty()) return y;

    int id_a = x;
    int id_b = y;
    long long ia = static_cast<long long>(teams[id_a].size()) - 1;
    long long ib = static_cast<long long>(teams[id_b].size()) - 1;
    long long la = first_occ[id_a][ia];
    long long lb = first_occ[id_b][ib];

    while (true) {
        long long sa = teams[id_a][ia];
        long long sb = teams[id_b][ib];

        long long rounds_b = (ib - lb) / sa;
        long long rounds_a = (ia - la) / sb;
        long long r = min(rounds_b, rounds_a);

        if (r > 0) {
            ib -= r * sa;
            ia -= r * sb;
        }

        // Execute one single attack by id_a
        ib -= sa;
        if (ib < 0) {
            return id_a;
        }

        lb = first_occ[id_b][ib];
        swap(id_a, id_b);
        swap(ia, ib);
        swap(la, lb);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, q;
    if (!(cin >> n >> k >> q)) return 0;

    vector<vector<int>> teams(k + 1);
    for (int i = 0; i < n; ++i) {
        int s, t;
        cin >> s >> t;
        teams[t].push_back(s);
    }

    vector<vector<int>> first_occ(k + 1);
    for (int t = 1; t <= k; ++t) {
        sort(teams[t].begin(), teams[t].end());
        int m = static_cast<int>(teams[t].size());
        first_occ[t].resize(m);
        for (int i = 0; i < m; ++i) {
            if (i > 0 && teams[t][i] == teams[t][i - 1]) {
                first_occ[t][i] = first_occ[t][i - 1];
            } else {
                first_occ[t][i] = i;
            }
        }
    }

    vector<int> version(k + 1, 0);
    unordered_map<BattleKey, int, BattleKeyHash> cache;
    cache.reserve(q);

    for (int query = 0; query < q; ++query) {
        int type;
        cin >> type;

        if (type == 1) {
            int p, x;
            cin >> p >> x;
            int idx = static_cast<int>(teams[x].size());
            if (idx > 0 && teams[x].back() == p) {
                first_occ[x].push_back(first_occ[x].back());
            } else {
                first_occ[x].push_back(idx);
            }
            teams[x].push_back(p);
            ++version[x];
        } else {
            int x, y;
            cin >> x >> y;
            BattleKey key{x, y, version[x], version[y]};
            auto it = cache.find(key);
            if (it != cache.end()) {
                cout << it->second << '\n';
            } else {
                int winner = simulateBattle(x, y, teams, first_occ);
                cache.emplace(key, winner);
                cout << winner << '\n';
            }
        }
    }

    return 0;
}
