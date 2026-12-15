#include <iostream>
#include <vector>
#include <climits>

using namespace std;

using ll = long long;

static ll dp[51][51][51][51];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<ll>> a(n + 1, vector<ll>(m + 1));
    vector<vector<ll>> pref(n + 1, vector<ll>(m + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> a[i][j];
            pref[i][j] = a[i][j]
                       + pref[i - 1][j]
                       + pref[i][j - 1]
                       - pref[i - 1][j - 1];
        }
    }

    auto sum = [&](int x1, int y1, int x2, int y2) -> ll {
        return pref[x2][y2]
             - pref[x1 - 1][y2]
             - pref[x2][y1 - 1]
             + pref[x1 - 1][y1 - 1];
    };

    for (int h = 1; h <= n; ++h) {
        for (int w = 1; w <= m; ++w) {
            for (int x = 1; x + h - 1 <= n; ++x) {
                for (int y = 1; y + w - 1 <= m; ++y) {
                    if (h == 1 && w == 1) {
                        dp[h][w][x][y] = 0;
                        continue;
                    }

                    ll cur = sum(x, y, x + h - 1, y + w - 1);
                    ll best = LLONG_MAX;

                    for (int i = 1; i < h; ++i) {
                        best = min(
                            best,
                            dp[i][w][x][y] +
                            dp[h - i][w][x + i][y]
                        );
                    }

                    for (int j = 1; j < w; ++j) {
                        best = min(
                            best,
                            dp[h][j][x][y] +
                            dp[h][w - j][x][y + j]
                        );
                    }

                    dp[h][w][x][y] = cur + best;
                }
            }
        }
    }

    cout << dp[n][m][1][1] << '\n';

    return 0;
}