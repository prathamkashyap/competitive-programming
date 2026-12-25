#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    // Bonus km from edges used in every valid path: (a_n, b_n) and all (b_i, a_{i+1})
    int fixed_bonus = (a[n - 1] == b[n - 1] ? 1 : 0);
    int cur = 0; // corresponds to e = 1 (all [a_i == b_{i+1}])

    for (int i = 0; i + 1 < n; ++i) {
        if (b[i] == a[i + 1]) ++fixed_bonus;
        if (a[i] == b[i + 1]) ++cur;
    }

    int best_bonus = cur;
    for (int i = 0; i + 1 < n; ++i) {
        // Move split e from i+1 to i+2: swap (a_i, b_{i+1}) for (a_i, b_i)
        cur += (a[i] == b[i] ? 1 : 0) - (a[i] == b[i + 1] ? 1 : 0);
        best_bonus = max(best_bonus, cur);
    }

    cout << (2 * n - 1) + fixed_bonus + best_bonus << '\n';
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
