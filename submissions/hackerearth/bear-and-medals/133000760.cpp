#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int gold = 0, silver = 0, bronze = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            int g, s, b;
            cin >> g >> s >> b;

            gold += g;
            silver += s;
            bronze += b;

            ans = max(ans, g + s + b);
        }

        ans = max({ans, gold, silver, bronze});

        cout << ans << '\n';
    }

    return 0;
}