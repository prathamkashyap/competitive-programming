#include <iostream>

using namespace std;

void solve() {
    int m;
    cin >> m;

    __int128 total_sum = 0;
    for (int i = 0; i < m; ++i) {
        long long len;
        int d;
        cin >> len >> d;
        total_sum += static_cast<__int128>(len) * d;
    }

    if (total_sum == 0) {
        cout << 0 << '\n';
    } else {
        int ans = static_cast<int>(1 + ((total_sum - 1) % 9));
        cout << ans << '\n';
    }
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
