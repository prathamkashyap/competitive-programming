
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<bool> present(101, false);

    int mn = INT_MAX;
    int mx = INT_MIN;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        present[x] = true;
        mn = min(mn, x);
        mx = max(mx, x);
    }

    for (int i = mn; i <= mx; i++) {
        if (!present[i]) {
            cout << "NO\n";
            return 0;
        }
    }

    cout << "YES\n";

    return 0;
}
