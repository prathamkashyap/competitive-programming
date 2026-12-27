#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> is_even(n + 1, 0);
    int ans = 0;

    for (int i = 1; i <= n; ++i) {
        int a;
        cin >> a;
        is_even[i] = ((__builtin_popcount(a) & 1) == 0);
        ans += is_even[i];
    }

    cout << ans;
    for (int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        int now_even = ((__builtin_popcount(x) & 1) == 0);
        ans += now_even - is_even[p];
        is_even[p] = now_even;
        cout << ' ' << ans;
    }
    cout << '\n';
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
