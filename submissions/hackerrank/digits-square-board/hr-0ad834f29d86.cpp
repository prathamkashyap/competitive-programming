#include <bits/stdc++.h>
using namespace std;

int n;
int board[32][32];
int pref[32][32];
int grundy[32][32][32][32];

bool isPrime(int x) {
    return x == 2 || x == 3 || x == 5 || x == 7;
}

bool allPrime(int x1, int y1, int x2, int y2) {
    int cnt = pref[x2][y2]
            - pref[x1 - 1][y2]
            - pref[x2][y1 - 1]
            + pref[x1 - 1][y1 - 1];

    return cnt == (x2 - x1 + 1) * (y2 - y1 + 1);
}

int getGrundy(int x1, int y1, int x2, int y2) {
    int &g = grundy[x1][y1][x2][y2];

    if (g != -1)
        return g;

    if (allPrime(x1, y1, x2, y2))
        return g = 0;

    bool seen[64] = {};

    for (int x = x1; x < x2; x++) {
        int v = getGrundy(x1, y1, x, y2) ^
                getGrundy(x + 1, y1, x2, y2);

        seen[v] = true;
    }

    for (int y = y1; y < y2; y++) {
        int v = getGrundy(x1, y1, x2, y) ^
                getGrundy(x1, y + 1, x2, y2);

        seen[v] = true;
    }

    g = 0;

    while (seen[g])
        g++;

    return g;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        cin >> n;

        memset(pref, 0, sizeof(pref));
        memset(grundy, -1, sizeof(grundy));

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cin >> board[i][j];

                pref[i][j] =
                    pref[i - 1][j] +
                    pref[i][j - 1] -
                    pref[i - 1][j - 1] +
                    isPrime(board[i][j]);
            }
        }

        int g = getGrundy(1, 1, n, n);

        cout << (g ? "First" : "Second") << '\n';
    }

    return 0;
}
