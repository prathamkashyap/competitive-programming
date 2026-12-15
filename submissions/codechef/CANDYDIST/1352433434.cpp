#include <bits/stdc++.h>
using namespace std;

// yE5pCbJVBszYx6E7jDhrymM3jhd1BPoMAlaJJ0KLzY8opDcPxjvraHBuERFGSg01Jv0iZbowCZxGP6QQ-prefix
#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, M;
        cin >> N >> M;

        if (N % M == 0 && (N / M) % 2 == 0) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}