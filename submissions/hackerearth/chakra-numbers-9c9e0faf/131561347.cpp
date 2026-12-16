#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<ll> a(n + 1), pref(n + 1);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];

        pref[i] = pref[i - 1];

        if ((a[i] & (a[i] << 1)) != 0)
            ++pref[i];
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        cout << pref[r] - pref[l - 1] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}