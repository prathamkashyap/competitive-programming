#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    if (n == 1) {
        cout << 0 << '\n';
        return;
    }

    int ans = a[n - 1] - a[0];

    // Case 2: Keep a[0] fixed, rotate [1..n-1] to place max at n-1
    for (int i = 1; i < n; ++i) {
        ans = max(ans, a[i] - a[0]);
    }

    // Case 3: Keep a[n-1] fixed, rotate [0..n-2] to place min at 0
    for (int i = 0; i < n - 1; ++i) {
        ans = max(ans, a[n - 1] - a[i]);
    }

    // Case 4: Rotate the entire array [0..n-1]
    for (int i = 0; i < n - 1; ++i) {
        ans = max(ans, a[i] - a[i + 1]);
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
