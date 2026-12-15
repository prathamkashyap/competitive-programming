#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    ll dp[101] = {};
    dp[1] = 1;

    for (int x = 2; x <= n; ++x) {
        for (int d = 2; d <= 9; ++d) {
            if (x % d == 0)
                dp[x] += dp[x / d];
        }
    }

    cout << dp[n] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}