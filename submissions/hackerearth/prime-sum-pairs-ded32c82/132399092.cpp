#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

using ll = long long;

const int MOD = 1000000007;

vector<vector<int>> buildPref(
    const vector<vector<int>>& dp, int mx
) {
    vector<vector<int>> pref(
        mx + 1, vector<int>(mx + 1, 0)
    );

    for (int i = 0; i <= mx; ++i) {
        for (int j = 0; j <= mx; ++j) {
            ll v = dp[i][j];

            if (i > 0)
                v += pref[i - 1][j];

            if (j > 0)
                v += pref[i][j - 1];

            if (i > 0 && j > 0)
                v -= pref[i - 1][j - 1];

            v %= MOD;

            if (v < 0)
                v += MOD;

            pref[i][j] = (int)v;
        }
    }

    return pref;
}

int rectSum(
    const vector<vector<int>>& pref,
    int x1, int y1, int x2, int y2, int mx
) {
    x1 = max(x1, 0);
    y1 = max(y1, 0);
    x2 = min(x2, mx);
    y2 = min(y2, mx);

    if (x1 > x2 || y1 > y2)
        return 0;

    ll v = pref[x2][y2];

    if (x1 > 0)
        v -= pref[x1 - 1][y2];

    if (y1 > 0)
        v -= pref[x2][y1 - 1];

    if (x1 > 0 && y1 > 0)
        v += pref[x1 - 1][y1 - 1];

    v %= MOD;

    if (v < 0)
        v += MOD;

    return (int)v;
}

void add(int& x, int v) {
    x += v;

    if (x >= MOD)
        x -= MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string N;
    cin >> N;

    int len = (int)N.size();
    int maxS = 9 * len;

    vector<vector<int>> lessL(
        maxS + 1, vector<int>(maxS + 1, 0)
    );

    vector<vector<int>> lessT(
        maxS + 1, vector<int>(maxS + 1, 0)
    );

    vector<int> eqL(maxS + 1, 0);

    // Digit sum of the prefix matching N exactly.
    int eqTsum = 0;

    int curMax = 0;

    for (char ch : N) {
        int c = ch - '0';
        int nextMax = curMax + 9;

        auto prefL = buildPref(lessL, curMax);
        auto prefT = buildPref(lessT, curMax);

        vector<vector<int>> nL(
            maxS + 1, vector<int>(maxS + 1, 0)
        );

        vector<vector<int>> nT(
            maxS + 1, vector<int>(maxS + 1, 0)
        );

        // Extend pairs that already satisfy x < y.
        for (int sx = 0; sx <= nextMax; ++sx) {
            for (int sy = 0; sy <= nextMax; ++sy) {
                // y was already smaller than N.
                int v = rectSum(
                    prefL,
                    sx - 9, sy - 9,
                    sx, sy, curMax
                );

                // y was matching N, but its digit is now smaller.
                int w = rectSum(
                    prefT,
                    sx - 9, sy - (c - 1),
                    sx, sy, curMax
                );

                add(v, w);
                nL[sx][sy] = v;

                // y continues matching N at this digit.
                nT[sx][sy] = rectSum(
                    prefT,
                    sx - 9, sy - c,
                    sx, sy - c, curMax
                );
            }
        }

        // Create pairs at their first differing digit.
        // The common prefix is already smaller than N.
        for (int p = 0; p <= curMax; ++p) {
            if (eqL[p] == 0)
                continue;

            for (int b = 1; b <= 9; ++b) {
                for (int a = 0; a < b; ++a)
                    add(nL[p + a][p + b], eqL[p]);
            }
        }

        // The common prefix still matches N.
        for (int b = 1; b <= c; ++b) {
            for (int a = 0; a < b; ++a) {
                if (b == c)
                    add(nT[eqTsum + a][eqTsum + b], 1);
                else
                    add(nL[eqTsum + a][eqTsum + b], 1);
            }
        }

        // Update equal prefixes.
        vector<int> nEqL(maxS + 1, 0);

        for (int p = 0; p <= curMax; ++p) {
            if (eqL[p] == 0)
                continue;

            for (int d = 0; d <= 9; ++d)
                add(nEqL[p + d], eqL[p]);
        }

        for (int d = 0; d < c; ++d)
            add(nEqL[eqTsum + d], 1);

        eqTsum += c;
        eqL.swap(nEqL);

        lessL.swap(nL);
        lessT.swap(nT);

        curMax = nextMax;
    }

    // Sieve all possible sums H(x) + H(y).
    int limit = 2 * maxS;

    vector<bool> prime(limit + 1, true);
    prime[0] = false;
    prime[1] = false;

    for (int i = 2; i * i <= limit; ++i) {
        if (prime[i]) {
            for (int j = i * i; j <= limit; j += i)
                prime[j] = false;
        }
    }

    int ans = 0;

    for (int sx = 0; sx <= maxS; ++sx) {
        for (int sy = sx + 1; sy <= maxS; ++sy) {
            if (!prime[sx + sy])
                continue;

            add(ans, lessL[sx][sy]);
            add(ans, lessT[sx][sy]);
        }
    }

    cout << ans << '\n';

    return 0;
}