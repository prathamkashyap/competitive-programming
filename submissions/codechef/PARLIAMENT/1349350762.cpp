#include <bits/stdc++.h>
using namespace std;

int main() {
    int t, n, x;
    cin >> t;
    while (t--) {
        cin >> n >> x;
        if (2 * x >= n) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
