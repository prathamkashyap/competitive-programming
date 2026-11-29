#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, ans;
        cin >> n >> ans;

        for (int i = 1; i < n; i++) {
            int x;
            cin >> x;
            ans &= x;
        }

        cout << ans << '\n';
    }

    return 0;
}