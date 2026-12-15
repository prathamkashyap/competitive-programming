#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int a, n;
        cin >> a >> n;

        int failedAt = -1;

        for (int i = 1; i <= n; i++) {
            int x;
            cin >> x;

            if (failedAt != -1) {
                continue;
            }

            if (x == 1) {
                a += 2;
            } else {
                a--;
            }

            if (a == 0 && i < n) {
                failedAt = i;
            }
        }

        if (failedAt == -1) {
            cout << "Yes " << a << '\n';
        } else {
            cout << "No " << failedAt << '\n';
        }
    }

    return 0;
}