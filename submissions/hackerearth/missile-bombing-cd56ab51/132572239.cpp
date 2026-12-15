#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> diff(n + 2, vector<int>(n + 2, 0));

    while (m--) {
        int p, a, b, c, d;
        cin >> p >> a >> b >> c >> d;

        diff[a][b] ^= p;
        diff[c + 1][b] ^= p;
        diff[a][d + 1] ^= p;
        diff[c + 1][d + 1] ^= p;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            diff[i][j] ^= diff[i - 1][j];
            diff[i][j] ^= diff[i][j - 1];
            diff[i][j] ^= diff[i - 1][j - 1];

            cout << diff[i][j] << (j == n ? '\n' : ' ');
        }
    }

    return 0;
}