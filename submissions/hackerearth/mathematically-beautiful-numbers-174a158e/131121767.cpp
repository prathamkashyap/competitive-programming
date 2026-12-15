#include <iostream>

using namespace std;

void solve() {
    long long x, k;
    cin >> x >> k;

    while (x > 0) {
        if (x % k > 1) {
            cout << "NO\n";
            return;
        }

        x /= k;
    }

    cout << "YES\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}