#include <iostream>
#include <vector>

using namespace std;

using ull = unsigned long long;
using ll = long long;

ll choose2(ll x) {
    return x * (x - 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<unsigned char>> a(N + 1, vector<unsigned char>(M + 1));

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) {
            int x;
            cin >> x;
            a[i][j] = x & 1;
        }
    }

    vector<vector<unsigned char>> p(N + 1, vector<unsigned char>(M + 1));

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) {
            p[i][j] = a[i][j] ^ p[i - 1][j] ^ p[i][j - 1] ^ p[i - 1][j - 1];
        }
    }

    int R = N + 1;
    int C = M + 1;

    int small = min(R, C);
    int large = max(R, C);

    int words = (large + 63) / 64;

    vector<vector<ull>> rows(small, vector<ull>(words));

    if (R <= C) {
        for (int i = 0; i < R; ++i) {
            for (int j = 0; j < C; ++j) {
                if (p[i][j])
                    rows[i][j >> 6] |= 1ULL << (j & 63);
            }
        }
    } else {
        for (int j = 0; j < C; ++j) {
            for (int i = 0; i < R; ++i) {
                if (p[i][j])
                    rows[j][i >> 6] |= 1ULL << (i & 63);
            }
        }
    }

    ll answer = 0;

    for (int i = 0; i < small; ++i) {
        for (int j = i + 1; j < small; ++j) {
            int diff = 0;

            for (int w = 0; w < words; ++w)
                diff += __builtin_popcountll(rows[i][w] ^ rows[j][w]);

            answer += choose2(diff) + choose2(large - diff);
        }
    }

    cout << answer << '\n';

    return 0;
}