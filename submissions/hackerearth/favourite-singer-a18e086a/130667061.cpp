#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll solve(ll n, vector<ll>& a) {
    unordered_map<ll, ll> freq;

    for (ll x : a)
        freq[x]++;

    ll mx = 0;
    for (auto &[_, cnt] : freq)
        mx = max(mx, cnt);

    ll ans = 0;
    for (auto &[_, cnt] : freq)
        if (cnt == mx)
            ans++;

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    vector<ll> a(n);
    for (ll &x : a)
        cin >> x;

    cout << solve(n, a);

    return 0;
}