#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> grid(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    const int MAXN = 401;
    vector<bool> prime(MAXN, true);

    prime[0] = prime[1] = false;

    for (int i = 2; i * i < MAXN; i++) {
        if (prime[i]) {
            for (int j = i * i; j < MAXN; j += i) {
                prime[j] = false;
            }
        }
    }

    int ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int sum = 0;

            if (i > 0) sum += grid[i - 1][j];
            if (i + 1 < n) sum += grid[i + 1][j];
            if (j > 0) sum += grid[i][j - 1];
            if (j + 1 < n) sum += grid[i][j + 1];

            if (prime[sum]) {
                ans++;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}