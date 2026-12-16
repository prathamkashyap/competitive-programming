#include <iostream>
#include <vector>
#include <utility>

using namespace std;

using ll = long long;

pair<ll, int> dp(const vector<int>& a, int p) {
    const ll NEG = -(1LL << 60);

    pair<ll, int> dp0 = {0, 0};
    pair<ll, int> dp1 = {NEG, 0};

    for (int x : a) {
        pair<ll, int> ndp0;

        if (dp0.first > dp1.first ||
            (dp0.first == dp1.first && dp0.second >= dp1.second)) {
            ndp0 = dp0;
        } else {
            ndp0 = dp1;
        }

        pair<ll, int> ndp1 = {
            dp0.first + x + p,
            dp0.second + 1
        };

        dp0 = ndp0;
        dp1 = ndp1;
    }

    if (dp0.first > dp1.first ||
        (dp0.first == dp1.first && dp0.second >= dp1.second)) {
        return dp0;
    }

    return dp1;
}

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    int ones = 0;

    for (int& x : a) {
        cin >> x;
        ones += x;
    }

    if (n == 1 || ones == 0 || ones == n) {
        cout << 0 << '\n';
        return;
    }

    if (ones > (n + 1) / 2) {
        cout << -1 << '\n';
        return;
    }

    int lo = -n - 1;
    int hi = n + 1;

    while (lo + 1 < hi) {
        int mid = lo + (hi - lo) / 2;

        if (dp(a, mid).second >= ones)
            hi = mid;
        else
            lo = mid;
    }

    auto res = dp(a, hi);

    ll kept = res.first - 1LL * hi * ones;
    cout << ones - kept << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}