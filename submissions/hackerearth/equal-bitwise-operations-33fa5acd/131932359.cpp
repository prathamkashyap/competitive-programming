#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

void solve() {
    int n;
    cin >> n;

    unordered_map<int, int> cnt;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        ++cnt[x];
    }

    vector<ll> pw(n + 1, 1);

    for (int i = 1; i <= n; ++i)
        pw[i] = (pw[i - 1] * 2) % MOD;

    ll ans = 0;

    for (auto &[x, f] : cnt) {
        if (x == 0)
            ans = (ans + pw[f] - 1 + MOD) % MOD;
        else
            ans = (ans + pw[f - 1]) % MOD;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}