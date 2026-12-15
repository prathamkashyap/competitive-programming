#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long m;
        cin >> m;

        if (m % 5 == 0 || m % 5 == 2) {
            cout << "Nakul\n";
        } else {
            cout << "RK\n";
        }
    }

    return 0;
}
