
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007;

ll modPow(ll base, ll exp) {
    ll result = 1;
    base %= MOD;

    while (exp > 0) {
        if (exp & 1) {
            result = result * base % MOD;
        }

        base = base * base % MOD;
        exp >>= 1;
    }

    return result;
}

void solve() {
    int b;
    cin >> b;

    vector<ll> beads(b);
    ll total = 0;

    for (int i = 0; i < b; i++) {
        cin >> beads[i];
        total += beads[i];
    }

    if (b == 1) {
        cout << modPow(beads[0], max(0LL, beads[0] - 2)) << '\n';
        return;
    }

    ll ans = modPow(total, b - 2);

    for (int i = 0; i < b; i++) {
        ans = ans * modPow(beads[i], beads[i] - 1) % MOD;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}
