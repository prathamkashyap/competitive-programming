#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    int mx = 1;

    for (int &x : a) {
        cin >> x;
        mx = max(mx, x);
    }

    // Smallest Prime Factor
    vector<int> spf(mx + 1);

    for (int i = 0; i <= mx; ++i)
        spf[i] = i;

    for (int i = 2; 1LL * i * i <= mx; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= mx; j += i) {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }

    vector<int> cost(n);

    for (int i = 0; i < n; ++i) {
        int x = a[i];

        while (x > 1) {
            x /= spf[x];
            ++cost[i];
        }
    }

    sort(cost.begin(), cost.end());

    // Prefix cost
    vector<long long> pref(n + 1, 0);

    for (int i = 0; i < n; ++i)
        pref[i + 1] = pref[i] + cost[i];

    while (q--) {
        long long k;
        cin >> k;

        int ans = upper_bound(pref.begin(), pref.end(), k) - pref.begin() - 1;

        cout << ans << '\n';
    }

    return 0;
}