#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    ll ans = 1;

    while (n--) {
        ll x;
        cin >> x;
        ans = (ans * x) % MOD;
    }

    cout << ans;

    return 0;
}