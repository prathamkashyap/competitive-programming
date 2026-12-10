#include <iostream>

using namespace std;

void solve() {
    long long x0, n;
    cin >> x0 >> n;

    long long r = n % 4;
    long long delta = 0;

    if (r == 1) {
        delta = -n;
    } else if (r == 2) {
        delta = 1;
    } else if (r == 3) {
        delta = n + 1;
    }

    if (x0 % 2 == 0) {
        cout << x0 + delta << '\n';
    } else {
        cout << x0 - delta << '\n';
    }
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
