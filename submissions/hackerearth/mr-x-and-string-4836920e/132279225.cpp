#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;

    string s, t;
    cin >> s >> t;

    int bad = 0;

    for (int i = 0; i < n; ++i)
        bad += (s[i] != t[i]);

    if (bad <= 1) {
        cout << "YES\n";
        return;
    }

    for (int p = 0; p < 2 * n; ++p) {
        for (int q = p + 1; q < 2 * n; ++q) {
            int i = p % n;
            int j = q % n;

            if (i == j)
                continue;

            char *x = (p < n) ? &s[p] : &t[p - n];
            char *y = (q < n) ? &s[q] : &t[q - n];

            int old = (s[i] != t[i]) + (s[j] != t[j]);

            swap(*x, *y);

            int cur = (s[i] != t[i]) + (s[j] != t[j]);

            swap(*x, *y);

            if (bad - old + cur <= 1) {
                cout << "YES\n";
                return;
            }
        }
    }

    cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}