#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
    string a, b;
    cin >> a >> b;

    if (a.size() < b.size()) {
        swap(a, b);
    }

    int n = static_cast<int>(a.size());
    int m = static_cast<int>(b.size());

    vector<int> dp(m + 1, 0);
    int max_len = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = m; j >= 1; --j) {
            if (a[i - 1] == b[j - 1]) {
                dp[j] = dp[j - 1] + 1;
                max_len = max(max_len, dp[j]);
            } else {
                dp[j] = 0;
            }
        }
    }

    cout << (n + m - 2 * max_len) << '\n';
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
