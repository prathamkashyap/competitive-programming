#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>

using namespace std;

using ll = long long;

const int MAXN = 500;
const ll INF = (1LL << 62);

ll gcdll(ll a, ll b) {
    a = abs(a);
    b = abs(b);

    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }

    return a;
}

int main() {
    int n;
    scanf("%d", &n);

    vector<vector<ll>> g(n, vector<ll>(n));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            scanf("%lld", &g[i][j]);
        }
    }

    vector<vector<ll>> dp(n + 1, vector<ll>(n, 0));

    for (int k = 1; k <= n; ++k) {
        for (int i = 0; i < n; ++i) {
            dp[k][i] = INF;

            for (int j = 0; j < n; ++j) {
                if (j == i || dp[k - 1][j] == INF) {
                    continue;
                }

                dp[k][i] = min(
                    dp[k][i],
                    dp[k - 1][j] + g[j][i]
                );
            }
        }
    }

    ll optP = 1;
    ll optQ = 0;

    for (int i = 0; i < n; ++i) {
        ll bestP = 0;
        ll bestQ = 1;
        bool found = false;

        for (int k = 0; k < n; ++k) {
            if (dp[n][i] == INF || dp[k][i] == INF) {
                continue;
            }

            ll p = dp[n][i] - dp[k][i];
            ll q = n - k;
            ll divisor = gcdll(p, q);

            p /= divisor;
            q /= divisor;

            if (!found ||
                static_cast<__int128>(p) * bestQ >
                static_cast<__int128>(q) * bestP) {
                bestP = p;
                bestQ = q;
                found = true;
            }
        }

        if (found &&
            static_cast<__int128>(bestP) * optQ <
            static_cast<__int128>(bestQ) * optP) {
            optP = bestP;
            optQ = bestQ;
        }
    }

    ll divisor = gcdll(optP, optQ);

    optP /= divisor;
    optQ /= divisor;

    printf("%lld/%lld\n", optP, optQ);

    return 0;
}
