#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007;

void solve() {
    int n;
    cin >> n;

    vector<int> bitCount(31, 0);
    vector<ll> power2(n + 1, 1);

    for (int i = 1; i <= n; i++) {
        power2[i] = (power2[i - 1] * 2) % MOD;
    }

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        for (int bit = 0; bit < 31; bit++) {
            if (x & (1 << bit)) {
                bitCount[bit]++;
            }
        }
    }

    ll ans = 0;

    for (int bit = 0; bit < 31; bit++) {
        if (bitCount[bit] == 0) {
            continue;
        }

        ll subsets = (power2[n] - power2[n - bitCount[bit]] + MOD) % MOD;
        ll contribution = subsets * ((1LL << bit) % MOD) % MOD;

        ans = (ans + contribution) % MOD;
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