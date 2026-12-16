#include <iostream>
#include <string>
#include <utility>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

pair<ll, ll> fib(ll n) {
    if (n == 0)
        return {0, 1};

    auto p = fib(n / 2);

    ll a = p.first;
    ll b = p.second;

    ll c = (a * ((2 * b % MOD - a + MOD) % MOD)) % MOD;
    ll d = (a * a % MOD + b * b % MOD) % MOD;

    if (n & 1)
        return {d, (c + d) % MOD};

    return {c, d};
}

void solve() {
    string n;
    ll m;

    cin >> n >> m;

    ll rem = 0;

    for (char c : n)
        rem = (rem * 10 + (c - '0')) % m;

    while (m) {
        ll x = rem % m;
        rem = m;
        m = x;
    }

    cout << fib(rem).first << '\n';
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