#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

void solve() {
    string s;
    cin >> s;

    int n = s.size();

    int close = 0;

    for (char c : s) {
        if (c == ')')
            ++close;
    }

    int open = 0;
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        if (s[i] == ')')
            --close;
        else
            ++open;

        ans = max(ans, 2 * min(open, close));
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