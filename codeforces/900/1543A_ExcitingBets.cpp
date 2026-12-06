#include <algorithm>
#include <cstdlib>
#include <iostream>

using namespace std;

void solve() {
    long long a, b;
    cin >> a >> b;

    if (a == b) {
        cout << "0 0\n";
        return;
    }

    long long g = abs(a - b);
    long long rem = a % g;
    long long moves = min(rem, g - rem);

    cout << g << ' ' << moves << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
