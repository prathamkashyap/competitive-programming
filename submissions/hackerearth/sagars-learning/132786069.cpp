#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n;
        cin >> n;

        if (n < 3) {
            cout << -1 << '\n';
        } else {
            long long g = n / 3;
            cout << g << " " << 2 * g << " " << 3 * g << '\n';
        }
    }

    return 0;
}
