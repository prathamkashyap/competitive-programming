#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    cin >> a >> b;

    if (a.size() != b.size()) {
        cout << -1 << '\n';
        return 0;
    }

    int zeroToOne = 0;
    int oneToZero = 0;

    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] == '0' && b[i] == '1') {
            zeroToOne++;
        } else if (a[i] == '1' && b[i] == '0') {
            oneToZero++;
        }
    }

    if (zeroToOne != oneToZero) {
        cout << -1 << '\n';
    } else {
        cout << zeroToOne << '\n';
    }

    return 0;
}