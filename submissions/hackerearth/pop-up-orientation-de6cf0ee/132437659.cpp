#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int x, y, l, m, a, b;
        cin >> x >> y >> l >> m >> a >> b;

        if (a + l <= x && b >= m)
            cout << "bottom-right\n";
        else if (a >= l && b >= m)
            cout << "bottom-left\n";
        else if (a + l <= x && b + m <= y)
            cout << "top-right\n";
        else
            cout << "top-left\n";
    }

    return 0;
}