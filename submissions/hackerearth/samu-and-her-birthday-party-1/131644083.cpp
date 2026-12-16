#include <iostream>
#include <string>

using namespace std;

using ll = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    int a[500];

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;

        int mask = 0;

        for (int j = 0; j < k; ++j) {
            if (s[j] == '1')
                mask |= (1 << j);
        }

        a[i] = mask;
    }

    int ans = k;

    for (int mask = 1; mask < (1 << k); ++mask) {
        bool ok = true;

        for (int i = 0; i < n; ++i) {
            if ((a[i] & mask) == 0) {
                ok = false;
                break;
            }
        }

        if (ok)
            ans = min(ans, __builtin_popcount(mask));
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