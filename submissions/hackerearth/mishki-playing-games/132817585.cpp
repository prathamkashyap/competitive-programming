#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> prefix(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        int moves = 0;

        while (x > 0) {
            moves++;
            x /= 2;
        }

        prefix[i] = prefix[i - 1] ^ (moves & 1);
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        int result = prefix[r] ^ prefix[l - 1];

        cout << (result ? "Mishki" : "Hacker") << '\n';
    }

    return 0;
}