#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    int m = n - k;
    int pos = (m + 1) / 2 - 1;

    ll ans = 0;

    for (int i = pos; i <= pos + k; ++i)
        ans = max(ans, a[i]);

    cout << ans << '\n';

    return 0;
}