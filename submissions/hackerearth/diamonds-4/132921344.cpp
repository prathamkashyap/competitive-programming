#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<char> prev(m), curr(m);
        int ans = 0;

        for (int j = 0; j < m; j++) {
            cin >> prev[j];
        }

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cin >> curr[j];
            }

            for (int j = 0; j < m - 1; j++) {
                if (prev[j] == '/' && prev[j + 1] == '\\' &&
                    curr[j] == '\\' && curr[j + 1] == '/') {
                    ans++;
                }
            }

            prev.swap(curr);
        }

        cout << ans << '\n';
    }

    return 0;
}