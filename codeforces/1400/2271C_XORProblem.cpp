#include <iostream>

using namespace std;

void solve() {
    int n;
    cin >> n;

    // H = largest power of 2 <= n, M = 2 * H
    int H = 1;
    while ((H << 1) <= n) {
        H <<= 1;
    }
    int M = H << 1;

    cout << (2 * M - 1) << '\n';

    int prev = 0;
    for (int i = 0; i < M; ++i) {
        int cur = (i < H) ? i : (M - 1 - (i - H));
        if (i > 0) {
            cout << (prev ^ cur) << ' ';
        }
        cout << 0 << (i + 1 == M ? '\n' : ' ');
        prev = cur;
    }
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
