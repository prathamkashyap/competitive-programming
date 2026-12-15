#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    const int B = 31;

    vector<vector<int>> pref(B, vector<int>(n + 1));

    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;

        for (int b = 0; b < B; ++b) {
            pref[b][i] = pref[b][i - 1] + ((x >> b) & 1);
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int n1 = x2 - x1 + 1;
        int n2 = y2 - y1 + 1;

        ll ans = 0;

        for (int b = 0; b < B; ++b) {
            int ones1 = pref[b][x2] - pref[b][x1 - 1];
            int ones2 = pref[b][y2] - pref[b][y1 - 1];

            int zeros1 = n1 - ones1;
            int zeros2 = n2 - ones2;

            ll cnt = 1LL * ones1 * zeros2 + 1LL * zeros1 * ones2;

            ans += cnt * (1LL << b);
        }

        cout << ans << '\n';
    }

    return 0;
}