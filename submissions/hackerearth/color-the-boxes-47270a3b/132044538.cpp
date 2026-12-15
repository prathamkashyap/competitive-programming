#include <iostream>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, m;
    cin >> n >> m;

    ll ans = 1;

    for (ll i = 1; i <= m; ++i)
        ans = ans * i % MOD;

    cout << ans << '\n';

    return 0;
}