#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n), pref(n + 1, 0);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];

        bool old = (a[i] % 2 == 0 || a[i] == 1);
        pref[i + 1] = pref[i] + old;
    }

    int q;
    cin >> q;

    while (q--) {
        int l, r;
        cin >> l >> r;

        int len = r - l + 1;
        int old = pref[r] - pref[l - 1];
        int cold = len - old;

        int ans = max(0, (cold - old + 1) / 2);
        cout << ans << '\n';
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