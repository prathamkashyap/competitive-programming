#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;

using ll = long long;

const int MOD = 1000000007;
const int MAXM = 6;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    string a, b;
    cin >> a >> b;

    int d = m + 1;

    // P represents the prefix transformation matrix.
    // Q represents its inverse.
    int P[MAXM][MAXM] = {};
    int Q[MAXM][MAXM] = {};
    int tmp[MAXM][MAXM] = {};

    for (int i = 0; i < d; ++i) {
        P[i][i] = 1;
        Q[i][i] = 1;
    }

    // Store the last row of every prefix matrix P[i].
    // Store the first column of every inverse matrix Q[i].
    vector<array<int, MAXM>> pref(n + 1);
    vector<array<int, MAXM>> inv(n + 1);

    for (int j = 0; j < d; ++j) {
        pref[0][j] = P[m][j];
        inv[0][j] = Q[j][0];
    }

    for (int i = 1; i <= n; ++i) {
        char c = a[i - 1];

        // P[i] = T(c) * P[i - 1].
        // Update rows in descending order.
        for (int j = m - 1; j >= 0; --j) {
            if (b[j] == c) {
                for (int k = 0; k < d; ++k) {
                    P[j + 1][k] += P[j][k];

                    if (P[j + 1][k] >= MOD)
                        P[j + 1][k] -= MOD;
                }
            }
        }

        // Q[i] = Q[i - 1] * inverse(T(c)).
        // Compute using the previous Q matrix.
        for (int r = 0; r < d; ++r) {
            for (int j = 0; j < d; ++j) {
                ll val = Q[r][j];

                for (int k = j + 1; k < d; ++k) {
                    if (b[k - 1] != c)
                        break;

                    if ((k - j) & 1)
                        val -= Q[r][k];
                    else
                        val += Q[r][k];
                }

                val %= MOD;

                if (val < 0)
                    val += MOD;

                tmp[r][j] = (int)val;
            }
        }

        for (int r = 0; r < d; ++r) {
            for (int j = 0; j < d; ++j)
                Q[r][j] = tmp[r][j];
        }

        for (int j = 0; j < d; ++j) {
            pref[i][j] = P[m][j];
            inv[i][j] = Q[j][0];
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int l, r;
        cin >> l >> r;

        ll ans = 0;

        // Answer = P[r][m] * inverse(P[l - 1])[:, 0].
        for (int k = 0; k < d; ++k) {
            ans = (ans + (ll)pref[r][k] * inv[l - 1][k]) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}