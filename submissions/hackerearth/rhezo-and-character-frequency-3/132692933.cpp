#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    char c;
    int p;

    cin >> s >> c >> p;

    int n = s.size();
    int z = 0;
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == c) {
            count++;
        }

        if (i >= p && s[i - p] == c) {
            count--;
        }

        if (i >= p - 1) {
            z = max(z, count);
        }
    }

    if (z == p) {
        cout << -1 << '\n';
        return 0;
    }

    int ans = -1;
    int windowSize = p - 1;

    if (windowSize == 0) {
        ans = n;
    } else {
        count = 0;

        for (int i = 0; i < n; i++) {
            if (s[i] == c) {
                count++;
            }

            if (i >= windowSize && s[i - windowSize] == c) {
                count--;
            }

            if (i >= windowSize - 1 && count == z) {
                ans = i + 1;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}