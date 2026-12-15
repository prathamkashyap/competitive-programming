#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    unordered_map<ll, ll> mp;
    ll ans = 0;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        ll key = x - i;

        ans += mp[key] * 2;
        mp[key]++;
    }

    cout << ans << '\n';

    return 0;
}