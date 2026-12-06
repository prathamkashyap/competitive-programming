#include <iostream>

using namespace std;

void solve() {
    long long n;
    cin >> n;

    if (n < 4 || n % 2 != 0) {
        cout << -1 << '\n';
        return;
    }

    long long minBuses = (n + 5) / 6;
    long long maxBuses = n / 4;

    cout << minBuses << ' ' << maxBuses << '\n';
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
