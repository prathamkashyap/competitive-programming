#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> w(n), h(n);
    ll sum = 0;

    for (int i = 0; i < n; ++i) {
        cin >> w[i] >> h[i];
        sum += w[i];
    }

    vector<ll> pref(n + 1, 0), suff(n + 1, 0);

    for (int i = 0; i < n; ++i)
        pref[i + 1] = max(pref[i], h[i]);

    for (int i = n - 1; i >= 0; --i)
        suff[i] = max(suff[i + 1], h[i]);

    for (int i = 0; i < n; ++i) {
        ll mx = max(pref[i], suff[i + 1]);
        cout << (sum - w[i]) * mx;
        cout << (i == n - 1 ? '\n' : ' ');
    }

    return 0;
}