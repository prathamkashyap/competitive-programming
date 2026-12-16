#include <bits/stdc++.h>
using namespace std;

using ll = int64_t;

inline int msb(ll x) {
    return 63 - __builtin_clzll(x);
}

inline ll bitwise_AND(ll l, ll r) {
    if (msb(l) != msb(r))
        return 0;

    return l & ~((1LL << (msb(l ^ r) + 1)) - 1);
}

inline ll solve(ll l, ll r, ll k) {
    if (k == 1)
        return r;

    const ll m = 1LL << msb(r);
    const ll u = m - 1;
    const ll v = k - 1;

    if (r - l == v)
        return bitwise_AND(l, r);

    ll ans = 0;

    if (u - l >= v)
        ans = max(ans, bitwise_AND(u - v, u));

    if (r - m >= v)
        ans = max(ans, bitwise_AND(r - v, r));

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    while (Q--) {
        ll l, r, k;
        cin >> l >> r >> k;

        cout << solve(l, r, k) << '\n';
    }

    return 0;
}