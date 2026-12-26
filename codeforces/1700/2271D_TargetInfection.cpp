#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    long long m, k;
    cin >> n >> m >> k;

    vector<long long> l(n), r(n), pref(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        cin >> l[i] >> r[i];
        pref[i + 1] = pref[i] + (r[i] - l[i] + 1);
    }

    if (k == 0) {
        cout << r[n - 1] + 1 << '\n';
        return;
    }

    // Two-pointer scan to compute f(l[i]) for every interval's left endpoint.
    int last_idx = -1;
    long long last_val = -1;
    int j = 0;
    for (int i = 0; i < n; ++i) {
        long long R = l[i] + m - 1;
        while (j < n && r[j] < R) {
            ++j;
        }
        long long cnt = pref[j];
        if (j < n && l[j] <= R) {
            cnt += R - l[j] + 1;
        }
        long long val = cnt - pref[i];
        if (val >= k) {
            last_idx = i;
            last_val = val;
        }
    }

    if (last_idx == -1) {
        cout << -1 << '\n';
        return;
    }

    if (last_val == k) {
        cout << l[last_idx] << '\n';
        return;
    }

    // Number of infected integers in [1, x]
    auto count_prefix = [&](long long x) -> long long {
        int idx = static_cast<int>(lower_bound(r.begin(), r.end(), x) - r.begin());
        long long cnt = pref[idx];
        if (idx < n && l[idx] <= x) {
            cnt += x - l[idx] + 1;
        }
        return cnt;
    };

    // On [l[last_idx], r[last_idx] + 1], f(s) is non-increasing with step in {-1, 0},
    // starting strictly above k and ending strictly below k.
    long long lo = l[last_idx], hi = r[last_idx] + 1;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        long long cnt_left = pref[last_idx] + (mid - l[last_idx]);
        long long val = count_prefix(mid + m - 1) - cnt_left;
        if (val == k) {
            cout << mid << '\n';
            return;
        } else if (val > k) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }

    cout << lo << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }

    return 0;
}
