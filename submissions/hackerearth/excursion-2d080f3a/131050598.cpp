#include <iostream>

using namespace std;

void solve() {
    int b, g, r;
    cin >> b >> g >> r;

    cout << (b + r - 1) / r + (g + r - 1) / r << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}