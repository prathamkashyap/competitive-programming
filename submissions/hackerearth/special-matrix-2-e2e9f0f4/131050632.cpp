#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

void solve() {
    int n, m;
    cin >> n >> m;

    int mx = n + m;

    vector<int> cnt(mx + 1, 0);

    for (int p = 2; p <= mx; p++) {
        if (cnt[p] == 0) {
            for (int j = p; j <= mx; j += p)
                cnt[j]++;
        }
    }

    ll ans = 0;

    for (int s = 2; s <= mx; s++) {
        int lo = max(1, s - m);
        int hi = min(n, s - 1);

        if (lo <= hi)
            ans += 1LL * (hi - lo + 1) * cnt[s];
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