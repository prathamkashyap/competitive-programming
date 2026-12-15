#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, x;
        cin >> n >> x;

        if (x >= n)
            cout << 0 << '\n';
        else
            cout << (n - x + 3) / 4 << '\n';
    }

    return 0;
}