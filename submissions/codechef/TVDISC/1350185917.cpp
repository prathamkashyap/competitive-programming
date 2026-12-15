#include <bits/stdc++.h>
using namespace std;

int main() {
    int t, a, b, c, d;
    cin >> t;

    while (t--) {
        cin >> a >> b >> c >> d;

        if (a - c < b - d) {
            cout << "first" << endl;
        } else {
            if (a - c > b - d) {
                cout << "second" << endl;
            } else {
                cout << "any" << endl;
            }
        }
    }

    return 0;
}
