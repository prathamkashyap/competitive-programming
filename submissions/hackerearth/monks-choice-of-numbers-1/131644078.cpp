#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);

    for (int &x : a)
        cin >> x;

    vector<int> cnt(n);

    for (int i = 0; i < n; ++i)
        cnt[i] = __builtin_popcount(a[i]);

    sort(cnt.rbegin(), cnt.rend());

    ll ans = 0;

    for (int i = 0; i < k; ++i)
        ans += cnt[i];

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