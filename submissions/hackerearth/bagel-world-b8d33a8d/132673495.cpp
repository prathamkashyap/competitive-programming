#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll modPow(ll a, ll b, ll mod) {
    ll result = 1;

    while (b > 0) {
        if (b & 1) {
            result = result * a % mod;
        }

        a = a * a % mod;
        b >>= 1;
    }

    return result;
}

class Combinatorics {
    int p;
    vector<int> fact, invFact;

public:
    Combinatorics(int prime) : p(prime) {
        fact.resize(p);
        invFact.resize(p);

        fact[0] = 1;

        for (int i = 1; i < p; i++) {
            fact[i] = 1LL * fact[i - 1] * i % p;
        }

        invFact[p - 1] = modPow(fact[p - 1], p - 2, p);

        for (int i = p - 2; i >= 0; i--) {
            invFact[i] = 1LL * invFact[i + 1] * (i + 1) % p;
        }
    }

    ll nCrSmall(int n, int r) {
        if (r > n || r < 0) {
            return 0;
        }

        return 1LL * fact[n] * invFact[r] % p
               * invFact[n - r] % p;
    }

    ll lucas(ll n, ll r) {
        if (r > n) {
            return 0;
        }

        ll result = 1;

        while (n > 0 || r > 0) {
            int ni = n % p;
            int ri = r % p;

            if (ri > ni) {
                return 0;
            }

            result = result * nCrSmall(ni, ri) % p;

            n /= p;
            r /= p;
        }

        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t, p;
    cin >> t >> p;

    Combinatorics comb(p);

    while (t--) {
        ll n, k;
        cin >> n >> k;

        ll total = n * (p - 1LL);

        ll ans = comb.lucas(total, k);

        if (k & 1) {
            ans = (p - ans) % p;
        }

        cout << ans << '\n';
    }

    return 0;
}