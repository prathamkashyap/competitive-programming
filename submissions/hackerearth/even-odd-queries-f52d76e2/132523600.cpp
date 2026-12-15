#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1), pref(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pref[i] = pref[i - 1] + (a[i] % 2 == 0);
    }

    while (q--) {
        int k, l, r;
        cin >> k >> l >> r;

        int len = r - l + 1;
        int even = pref[r] - pref[l - 1];
        int cnt = (k == 0 ? even : len - even);

        if (cnt == 0) {
            cout << 0 << '\n';
        } else if (cnt == len) {
            cout << 1 << '\n';
        } else {
            int g = gcd(cnt, len);
            cout << cnt / g << ' ' << len / g << '\n';
        }
    }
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