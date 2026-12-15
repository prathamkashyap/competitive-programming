#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

using ll = long long;

void solve() {
    string s;
    cin >> s;

    unordered_map<int, ll> mp;

    int mask = 0;
    ll ans = 0;

    mp[0] = 1;

    for (char c : s) {
        mask ^= (1 << (c - 'a'));

        ans += mp[mask];
        mp[mask]++;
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