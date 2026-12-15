#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;
const ll PHI = MOD - 1;

ll modPow(ll a, ll b) {
    ll ans = 1;
    a %= MOD;

    while (b > 0) {
        if (b & 1)
            ans = ans * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return ans;
}

vector<int> getPrimes(int m) {
    int lim = max(20, 20 * m);

    while (true) {
        vector<bool> prime(lim + 1, true);
        prime[0] = prime[1] = false;

        for (int i = 2; 1LL * i * i <= lim; ++i) {
            if (prime[i]) {
                for (ll j = 1LL * i * i; j <= lim; j += i)
                    prime[j] = false;
            }
        }

        vector<int> p;
        p.reserve(m);

        for (int i = 2; i <= lim && (int)p.size() < m; ++i) {
            if (prime[i])
                p.push_back(i);
        }

        if ((int)p.size() == m)
            return p;

        lim *= 2;
    }
}

void solve() {
    int n, m;
    cin >> n >> m;

    vector<ll> e(m, 0);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            ll x;
            cin >> x;
            e[j] = (e[j] + x) % PHI;
        }
    }

    vector<int> p = getPrimes(m);

    ll ans = 1;

    for (int j = 0; j < m; ++j) {
        ll num = (modPow(p[j], e[j] + 1) - 1 + MOD) % MOD;
        ll den = modPow(p[j] - 1, MOD - 2);

        ll cur = num * den % MOD;
        ans = ans * cur % MOD;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}