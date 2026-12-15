#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

ll modPow(ll a, ll b) {
    ll result = 1;
    a %= MOD;

    while (b > 0) {
        if (b & 1LL) {
            result = result * a % MOD;
        }

        a = a * a % MOD;
        b >>= 1;
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, t, a, b;
    cin >> n >> t >> a >> b;

    ll p = modPow(n - 1, t - 1);
    ll sign = ((t - 1) % 2 == 0) ? 1 : MOD - 1;
    ll invN = modPow(n, MOD - 2);

    ll ans;

    if (a == b) {
        ans = (p + (n - 1) * sign % MOD) % MOD;
        ans = ans * invN % MOD;
    } else {
        ans = (p - sign + MOD) % MOD;
        ans = ans * invN % MOD;
        ans = ans * 2 % MOD;
    }

    cout << ans << '\n';

    return 0;
}