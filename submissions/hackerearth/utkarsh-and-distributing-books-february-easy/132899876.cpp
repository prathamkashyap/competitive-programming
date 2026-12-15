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

        int mn = INT_MAX;
        long long sum = 0;

        for (int i = 0; i < n; i++) {
            int b;
            cin >> b;

            mn = min(mn, b);
            sum += b;
        }

        cout << mn - 1 << " " << sum - n << '\n';
    }

    return 0;
}