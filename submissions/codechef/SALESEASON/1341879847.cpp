#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int x;
        cin >> x;

        if (x > 5000)
            x -= 500;
        else if (x > 1000)
            x -= 100;
        else if (x > 100)
            x -= 25;

        cout << x << '\n';
    }

    return 0;
}
