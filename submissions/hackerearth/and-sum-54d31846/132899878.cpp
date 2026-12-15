#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

const ll MOD = 1000000007;

ll modPow(ll a, ll b) {
    ll ans = 1;

    while (b) {
        if (b & 1)
            ans = ans * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return ans;
}

void solve() {
    int n;
    cin >> n;

    vector<int> cnt(31, 0);

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;

        for (int bit = 0; bit <= 30; ++bit) {
            if (x & (1LL << bit))
                cnt[bit]++;
        }
    }

    ll ans = 0;

    for (int bit = 0; bit <= 30; ++bit) {
        if (cnt[bit] == 0)
            continue;

        ll ways = (modPow(2, cnt[bit]) - 1 + MOD) % MOD;
        ll val = (1LL << bit) % MOD;

        ans = (ans + ways * val) % MOD;
    }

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