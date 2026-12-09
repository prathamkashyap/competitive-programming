#include <cmath>
#include <iostream>
#include <numeric>

using namespace std;

void solve() {
    int n;
    cin >> n;

    int max_k = 0;
    for (int i = 1; i <= n; ++i) {
        int p_i;
        cin >> p_i;
        max_k = gcd(max_k, abs(p_i - i));
    }

    cout << max_k << '\n';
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
