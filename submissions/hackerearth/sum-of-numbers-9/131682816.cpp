#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<ll> a(n);

        for (ll &x : a)
            cin >> x;

        ll s;
        cin >> s;

        bool ok = false;

        for (int mask = 0; mask < (1 << n); ++mask) {
            ll sum = 0;

            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i))
                    sum += a[i];
            }

            if (sum == s) {
                ok = true;
                break;
            }
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }

    return 0;
}