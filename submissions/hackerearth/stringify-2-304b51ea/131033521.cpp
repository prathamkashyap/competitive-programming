#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

void solve() {
    int n, a, b;
    string s;

    cin >> n >> a >> b;
    cin >> s;

    int cnt[3] = {};

    for (char c : s) {
        if (c >= '0' && c <= '2')
            cnt[c - '0']++;
    }

    int mv[3][3] = {};
    int ans = 0;

    auto move = [&](int x, int y, int z) {
        mv[x][y] += z;
        cnt[x] -= z;
        cnt[y] += z;
        ans += z;
    };

    // First use surplus 0s to satisfy missing 1s.
    if (cnt[0] > a && cnt[1] < b) {
        int z = min(cnt[0] - a, b - cnt[1]);
        move(0, 1, z);
    }

    // Then use surplus 1s to satisfy missing 0s.
    if (cnt[1] > b && cnt[0] < a) {
        int z = min(cnt[1] - b, a - cnt[0]);
        move(1, 0, z);
    }

    // Fill missing 0s using 2s.
    if (cnt[0] < a)
        move(2, 0, a - cnt[0]);

    // Remove surplus 0s.
    if (cnt[0] > a)
        move(0, 2, cnt[0] - a);

    // Fill missing 1s using 2s.
    if (cnt[1] < b)
        move(2, 1, b - cnt[1]);

    // Remove surplus 1s.
    if (cnt[1] > b)
        move(1, 2, cnt[1] - b);

    /*
        Construct the lexicographically smallest valid password.

        Once the required counts are known, the smallest possible
        string is simply:

        000...0111...1222...2
    */

    string res;

    res.append(a, '0');
    res.append(b, '1');
    res.append(n - a - b, '2');

    cout << ans << '\n';
    cout << res << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}