#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int dist(int a, int b) {
    int d = abs(a - b);
    return min(d, 26 - d);
}

void solve() {
    string a, b;
    int k;

    cin >> a >> b >> k;

    if (k >= 13) {
        cout << 0 << '\n';
        return;
    }

    int cnt[26] = {};

    for (char c : a)
        ++cnt[c - 'a'];

    for (char c : b)
        ++cnt[c - 'a'];

    int ans = 1e9;

    // Try every arc of K + 1 consecutive characters
    for (int s = 0; s < 26; ++s) {
        int cost = 0;

        for (int c = 0; c < 26; ++c) {
            int d = 1e9;

            // Find the nearest character belonging to this arc
            for (int j = 0; j <= k; ++j) {
                int x = (s + j) % 26;
                d = min(d, dist(c, x));
            }

            cost += cnt[c] * d;
        }

        ans = min(ans, cost);
    }

    cout << ans << '\n';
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