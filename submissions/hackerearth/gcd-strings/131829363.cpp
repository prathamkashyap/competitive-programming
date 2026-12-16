#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

ll modPow(ll a, ll b) {
    ll res = 1;

    while (b) {
        if (b & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

// 1 + r + r^2 + ... + r^(n-1)
ll geom(ll r, ll n) {
    if (n == 0)
        return 0;

    if (n & 1) {
        return (geom(r, n - 1) + modPow(r, n - 1)) % MOD;
    }

    ll half = geom(r, n / 2);
    ll p = modPow(r, n / 2);

    return half * (1 + p) % MOD;
}

void solve() {
    ll x, y;
    cin >> x >> y;

    vector<ll> v;
    v.push_back(x);
    v.push_back(y);

    while (v[v.size() - 2] % v.back() != 0)
        v.push_back(v[v.size() - 2] % v.back());

    int m = v.size();

    // F[i] = value of g(v[i], v[i+1])
    vector<ll> F(m);

    // Last Euclidean pair: g(a,b) where a % b == 0
    // = 100...0, whose value is 2^(a-1)
    F[m - 2] = modPow(2, v[m - 2] - 1);

    // Prefix of length b of 100...0 = 100...0
    F[m - 1] = modPow(2, v[m - 1] - 1);

    for (int i = m - 3; i >= 0; --i) {
        ll q = v[i] / v[i + 1];
        ll rem = v[i + 2];

        // q complete copies of F[i+1],
        // followed by the first 'rem' bits, which equal F[i+2].
        ll shift = modPow(2, rem);

        ll base = modPow(2, v[i + 1]);

        ll s = geom(base, q);

        F[i] = (F[i + 1] * shift % MOD * s + F[i + 2]) % MOD;
    }

    cout << F[0] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}