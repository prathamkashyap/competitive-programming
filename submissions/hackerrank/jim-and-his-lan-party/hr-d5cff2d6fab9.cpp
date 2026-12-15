#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class DSU {
private:
    vector<int> parent, sz;
    vector<unordered_map<int, int>> gameCount;
    const vector<int>& totalPlayers;
    vector<int>& answer;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

public:
    DSU(int n, const vector<int>& games,
        const vector<int>& total,
        vector<int>& ans)
        : parent(n), sz(n, 1),
          gameCount(n),
          totalPlayers(total), answer(ans) {

        for (int i = 0; i < n; ++i) {
            parent[i] = i;
            gameCount[i][games[i]] = 1;
        }
    }

    void unite(int u, int v, int wire) {
        int a = find(u);
        int b = find(v);

        if (a == b) {
            return;
        }

        // Always merge the smaller component into the larger.
        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];

        for (const auto& entry : gameCount[b]) {
            int game = entry.first;
            int count = entry.second;

            int& mergedCount = gameCount[a][game];
            mergedCount += count;

            if (mergedCount == totalPlayers[game] &&
                answer[game] == -1) {
                answer[game] = wire;
            }
        }

        // Release the smaller component's map.
        unordered_map<int, int>().swap(gameCount[b]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<int> games(n);
    vector<int> totalPlayers(m + 1, 0);

    for (int i = 0; i < n; ++i) {
        cin >> games[i];

        ++totalPlayers[games[i]];
    }

    vector<int> answer(m + 1, -1);

    // A game with only one player is immediately playable.
    for (int game = 1; game <= m; ++game) {
        if (totalPlayers[game] == 1) {
            answer[game] = 0;
        }
    }

    DSU dsu(n, games, totalPlayers, answer);

    for (int i = 1; i <= q; ++i) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        dsu.unite(u, v, i);
    }

    for (int game = 1; game <= m; ++game) {
        cout << answer[game] << '\n';
    }

    return 0;
}
