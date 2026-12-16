#include <iostream>
#include <algorithm>
#include <cstdlib>

using namespace std;

using ll = long long;

ll makePalindrome(ll p, int len) {
    int h = (len + 1) / 2;
    int k = len / 2;

    ll x = p << k;

    for (int i = 0; i < k; ++i) {
        if ((p >> (h - 1 - i)) & 1LL)
            x |= 1LL << i;
    }

    return x;
}

ll solve(ll n) {
    if (n <= 1)
        return 0;

    int len = 64 - __builtin_clzll(n);
    int h = (len + 1) / 2;
    int k = len / 2;

    ll pref = n >> k;
    ll ans = n;

    for (ll d = -1; d <= 1; ++d) {
        ll p = pref + d;

        if (p < (1LL << (h - 1)) || p >= (1LL << h))
            continue;

        ll x = makePalindrome(p, len);
        ans = min(ans, llabs(n - x));
    }

    if (len > 1) {
        ll p = (1LL << (len - 1)) - 1;
        ans = min(ans, llabs(n - p));
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll n;
        cin >> n;
        cout << solve(n) << '\n';
    }

    return 0;
}