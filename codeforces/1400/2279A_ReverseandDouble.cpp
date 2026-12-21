#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int m = n - 1;
    vector<int> d(m);
    int m1 = -1, m2 = -1, m3 = -1;
    int idx1 = -1, idx2 = -1;

    for (int i = 0; i < m; ++i) {
        d[i] = abs(a[i] - a[i + 1]);
        if (d[i] > m1) {
            m3 = m2;
            m2 = m1;
            idx2 = idx1;
            m1 = d[i];
            idx1 = i;
        } else if (d[i] > m2) {
            m3 = m2;
            m2 = d[i];
            idx2 = i;
        } else if (d[i] > m3) {
            m3 = d[i];
        }
    }

    int ans = m1;
    if (ans == 0) {
        cout << 0 << '\n';
        return;
    }

    // pref[i] = max(d[0 .. i - 1]), suff[i] = max(d[i .. n - 2])
    vector<int> pref(n, 0);
    for (int i = 1; i < n; ++i) {
        pref[i] = max(pref[i - 1], d[i - 1]);
    }
    vector<int> suff(n, 0);
    for (int i = n - 2; i >= 0; --i) {
        suff[i] = max(suff[i + 1], d[i]);
    }

    // Case 1: Eliminate the unique pair of top 2 gaps -> unique segment [i1 + 1, i2]
    if (m2 > m3) {
        int i1 = idx1;
        int i2 = idx2;
        if (i1 > i2) {
            swap(i1, i2);
        }
        int l = i1 + 1;
        int r = i2;

        int cur = max(pref[l - 1], suff[r + 1]);
        cur = max(cur, abs(a[l - 1] - 2 * a[r]));
        cur = max(cur, abs(2 * a[l] - a[r + 1]));
        for (int i = l; i < r; ++i) {
            cur = max(cur, 2 * d[i]);
        }
        ans = min(ans, cur);
    }

    // Case 2: Eliminate only the unique largest gap k -> either r = k or l = k + 1
    if (m1 > m2) {
        int k = idx1;

        // Option A: r = k, try all l in [0, k]
        int right_side = suff[k + 1];
        int inner_max = 0;
        for (int l = k; l >= 0; --l) {
            if (l < k) {
                inner_max = max(inner_max, d[l]);
            }
            int cur = max(right_side, 2 * inner_max);
            if (cur >= ans) {
                break;
            }
            if (l > 0) {
                cur = max(cur, pref[l - 1]);
                cur = max(cur, abs(a[l - 1] - 2 * a[k]));
            }
            cur = max(cur, abs(2 * a[l] - a[k + 1]));
            ans = min(ans, cur);
        }

        // Option B: l = k + 1, try all r in [k + 1, n - 1]
        int left_side = pref[k];
        inner_max = 0;
        for (int r = k + 1; r < n; ++r) {
            if (r > k + 1) {
                inner_max = max(inner_max, d[r - 1]);
            }
            int cur = max(left_side, 2 * inner_max);
            if (cur >= ans) {
                break;
            }
            cur = max(cur, abs(a[k] - 2 * a[r]));
            if (r + 1 < n) {
                cur = max(cur, abs(2 * a[k + 1] - a[r + 1]));
                cur = max(cur, suff[r + 1]);
            }
            ans = min(ans, cur);
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
