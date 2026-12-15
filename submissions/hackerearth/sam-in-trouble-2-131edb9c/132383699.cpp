#include <iostream>

using namespace std;

using ll = long long;
using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll x1, y1, x2, y2;
        ll x3, y3, x4, y4;

        cin >> x1 >> y1 >> x2 >> y2;
        cin >> x3 >> y3 >> x4 >> y4;

        if ((x1 == x2 && y1 == y2) ||
            (x3 == x4 && y3 == y4)) {
            cout << "INVALID\n";
            continue;
        }

        ll dx1 = x2 - x1;
        ll dy1 = y2 - y1;
        ll dx2 = x4 - x3;
        ll dy2 = y4 - y3;

        i128 dot = (i128)dx1 * dx2 + (i128)dy1 * dy2;

        cout << (dot == 0 ? "YES" : "NO") << '\n';
    }

    return 0;
}