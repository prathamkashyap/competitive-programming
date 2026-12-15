#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while (t--) {
        int x, y, z; cin >> x >> y >> z;
        cout << max(0, z - y / x) << '\n';
    }
}
