#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll P;
    int Q;

    cin >> P;
    cin >> Q;

    int lim = sqrt((long double)P);
    while (1LL * (lim + 1) * (lim + 1) <= P)
        ++lim;
    while (1LL * lim * lim > P)
        --lim;

    vector<bool> isPrime(P + 1, true);
    if (P >= 0) isPrime[0] = false;
    if (P >= 1) isPrime[1] = false;

    for (int i = 2; 1LL * i * i <= P; ++i) {
        if (isPrime[i]) {
            for (ll j = 1LL * i * i; j <= P; j += i)
                isPrime[j] = false;
        }
    }

    vector<int> pc(P + 1, 0);
    for (int i = 1; i <= P; ++i)
        pc[i] = pc[i - 1] + isPrime[i];

    vector<int> primes;
    for (int i = 2; i <= lim; ++i) {
        if (isPrime[i])
            primes.push_back(i);
    }

    int half = 0;
    ll x = 1;
    while (x * 2 <= lim) {
        x *= 2;
        ++half;
    }

    vector<vector<ll>> dp(half + 1, vector<ll>(lim + 1));
    dp[0][1] = 1;

    for (int k = 1; k <= half; ++k) {
        for (int x = 1; x <= lim; ++x) {
            if (dp[k - 1][x] == 0)
                continue;

            for (int p : primes) {
                if (1LL * x * p > lim)
                    break;

                dp[k][x * p] += dp[k - 1][x];
                if (dp[k][x * p] >= MOD)
                    dp[k][x * p] -= MOD;
            }
        }
    }

    int maxLen = 0;
    x = 1;
    while (x <= P / 2) {
        x *= 2;
        ++maxLen;
    }

    vector<ll> ans(maxLen + 1, 0);

    for (int len = 1; len <= maxLen; ++len) {
        int k = len / 2;
        ll cur = 0;

        if (len % 2 == 0) {
            for (int p = 1; p <= lim; ++p) {
                cur += dp[k][p];
                if (cur >= MOD)
                    cur -= MOD;
            }
        } else {
            for (int p = 1; p <= lim; ++p) {
                if (dp[k][p] == 0)
                    continue;

                ll y = P / (1LL * p * p);
                if (y < 2)
                    continue;

                cur = (cur + dp[k][p] * pc[y]) % MOD;
            }
        }

        ans[len] = cur;
    }

    for (int i = 1; i <= maxLen; ++i)
        ans[i] = (ans[i] + ans[i - 1]) % MOD;

    while (Q--) {
        ll N;
        cin >> N;

        if (N > maxLen)
            N = maxLen;

        cout << ans[N] << ' ';
    }

    return 0;
}