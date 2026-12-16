#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        int n = s.size(), ans = 0;

        for (int i = 0; i < n; i++) {
            if (s[i] == 'W') {
                bool destroyed = false;

                for (int j = max(0, i - 2); j <= min(n - 1, i + 2); j++) {
                    if (s[j] == 'B') {
                        destroyed = true;
                        break;
                    }
                }

                if (destroyed)
                    ans++;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}