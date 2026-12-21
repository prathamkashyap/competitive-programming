#include <iostream>
#include <vector>

using namespace std;

static constexpr long long MOD = 998244353;

void solve() {
    long long n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // All subsets of size 1 or 2 have at most 2 elements, so they are always balanced
    long long ans = (n + n * (n - 1) / 2) % MOD;

    // For subsets of size >= 3 ending at a[i] = x:
    // dp0[i]: last 3 elements are (x - 2, x - 1, x)
    // dp1[i]: last 3 elements are (x - 3, x - 2, x)
    // dp2[i]: last 3 elements are (x - 3, x - 1, x)
    vector<int> dp0(n, 0), dp1(n, 0), dp2(n, 0);

    for (int i = 0; i < n; ++i) {
        int idx1 = -1, idx2 = -1, idx3 = -1;
        for (int j = i - 1; j >= 0 && a[i] - a[j] <= 3; --j) {
            int d = a[i] - a[j];
            if (d == 1) {
                idx1 = j;
            } else if (d == 2) {
                idx2 = j;
            } else {
                idx3 = j;
            }
        }

        long long v0 = 0, v1 = 0, v2 = 0;

        if (idx1 != -1) {
            if (idx2 != -1) {
                v0 += 1;            // base triple (x - 2, x - 1, x)
            }
            if (idx3 != -1) {
                v2 += 1;            // base triple (x - 3, x - 1, x)
            }
            v0 += dp2[idx1];        // extend state 2 at x - 1
            v2 += dp1[idx1];        // extend state 1 at x - 1
        }

        if (idx2 != -1) {
            if (idx3 != -1) {
                v1 += 1;            // base triple (x - 3, x - 2, x)
            }
            v1 += dp0[idx2];        // extend state 0 at x - 2
            v1 += dp2[idx2];        // extend state 2 at x - 2
        }

        dp0[i] = static_cast<int>(v0 % MOD);
        dp1[i] = static_cast<int>(v1 % MOD);
        dp2[i] = static_cast<int>(v2 % MOD);

        ans = (ans + dp0[i] + dp1[i] + dp2[i]) % MOD;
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
