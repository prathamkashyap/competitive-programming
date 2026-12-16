#include <iostream>
#include <utility>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

pair<ll, ll> fib(ll n) {
    if (n == 0)
        return {0, 1};

    auto [a, b] = fib(n / 2);

    ll c = a * ((2 * b % MOD - a + MOD) % MOD) % MOD;
    ll d = (a * a % MOD + b * b % MOD) % MOD;

    if (n & 1)
        return {d, (c + d) % MOD};

    return {c, d};
}

void solve() {
    ll n, m;
    cin >> n >> m;

    ll ans = (fib(n + m + 3).first - fib(n + 2).first + MOD) % MOD;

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