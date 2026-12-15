#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int a, b, x, y;
        cin >> a >> b >> x >> y;

        if (x * y >= a * b)
            cout << "Yes\n";
        else
            cout << "No\n";
    }

    return 0;
}