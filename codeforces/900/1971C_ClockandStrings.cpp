#include <algorithm>
#include <iostream>

using namespace std;

void solve() {
    int a, b, c, d;
    cin >> a >> b >> c >> d;

    if (a > b) {
        swap(a, b);
    }

    bool c_inside = (a < c && c < b);
    bool d_inside = (a < d && d < b);

    if (c_inside != d_inside) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
