#include <iostream>

using namespace std;

void solve() {
    int n;
    long long x, y;
    cin >> n >> x >> y;

    int parity = static_cast<int>(x & 1LL);
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        parity ^= static_cast<int>(a & 1LL);
    }

    cout << (parity == static_cast<int>(y & 1LL) ? "Alice\n" : "Bob\n");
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
