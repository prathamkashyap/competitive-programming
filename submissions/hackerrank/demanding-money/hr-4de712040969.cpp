#include <bits/stdc++.h>
using namespace std;

vector<long> demandingMoney(vector<int> money, vector<vector<int>> roads) {
    int n = money.size();
    int n1 = n / 2;
    int n2 = n - n1;

    vector<unsigned long long> adj(n, 0);

    for (const auto& road : roads) {
        int u = road[0] - 1;
        int v = road[1] - 1;

        adj[u] |= 1ULL << v;
        adj[v] |= 1ULL << u;
    }

    int size1 = 1 << n1;
    int size2 = 1 << n2;

    const long long NEG = LLONG_MIN / 4;

    vector<long long> best(size2, NEG);
    vector<long long> ways(size2, 0);

    vector<int> adj2(n2, 0);

    for (int i = 0; i < n2; i++) {
        adj2[i] = (adj[n1 + i] >> n1) & (size2 - 1);
    }

    best[0] = 0;
    ways[0] = 1;

    for (int mask = 1; mask < size2; mask++) {
        int bit = __builtin_ctz(mask);
        int prev = mask & (mask - 1);

        if (best[prev] != NEG && !(adj2[bit] & prev)) {
            best[mask] = best[prev] + money[n1 + bit];
            ways[mask] = 1;
        }
    }

    for (int bit = 0; bit < n2; bit++) {
        for (int mask = 0; mask < size2; mask++) {
            if (!(mask & (1 << bit))) {
                continue;
            }

            int prev = mask ^ (1 << bit);

            if (best[prev] > best[mask]) {
                best[mask] = best[prev];
                ways[mask] = ways[prev];
            } else if (best[prev] == best[mask]) {
                ways[mask] += ways[prev];
            }
        }
    }

    vector<int> adj1(n1, 0);
    vector<int> cross(n1, 0);

    for (int i = 0; i < n1; i++) {
        adj1[i] = adj[i] & (size1 - 1);
        cross[i] = (adj[i] >> n1) & (size2 - 1);
    }

    vector<long long> sum(size1, NEG);
    vector<int> forbidden(size1, 0);

    sum[0] = 0;

    long long maxMoney = NEG;
    long long totalWays = 0;

    for (int mask = 0; mask < size1; mask++) {
        if (mask > 0) {
            int bit = __builtin_ctz(mask);
            int prev = mask & (mask - 1);

            forbidden[mask] = forbidden[prev] | cross[bit];

            if (sum[prev] != NEG && !(adj1[bit] & prev)) {
                sum[mask] = sum[prev] + money[bit];
            }
        }

        if (sum[mask] == NEG) {
            continue;
        }

        int allowed = (size2 - 1) ^ forbidden[mask];

        long long currentMoney = sum[mask] + best[allowed];
        long long currentWays = ways[allowed];

        if (currentMoney > maxMoney) {
            maxMoney = currentMoney;
            totalWays = currentWays;
        } else if (currentMoney == maxMoney) {
            totalWays += currentWays;
        }
    }

    return {
        static_cast<long>(maxMoney),
        static_cast<long>(totalWays)
    };
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> money(n);

    for (int i = 0; i < n; i++) {
        cin >> money[i];
    }

    vector<vector<int>> roads(m, vector<int>(2));

    for (int i = 0; i < m; i++) {
        cin >> roads[i][0] >> roads[i][1];
    }

    vector<long> result = demandingMoney(money, roads);

    cout << result[0] << " " << result[1] << '\n';

    return 0;
}
