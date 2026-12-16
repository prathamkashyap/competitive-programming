#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, x;
    cin >> n >> k >> x;

    vector<int> nxt(n + 1);

    for (int i = 1; i <= n; i++) {
        nxt[i] = (i == n ? 1 : i + 1);
    }

    int remaining = n;
    int curr = x;

    while (remaining > 1) {
        int kills = curr % k;

        if (kills >= remaining - 1) {
            break;
        }

        for (int i = 0; i < kills; i++) {
            nxt[curr] = nxt[nxt[curr]];
            remaining--;
        }

        curr = nxt[curr];
    }

    cout << curr << '\n';

    return 0;
}