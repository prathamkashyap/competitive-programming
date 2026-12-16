#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int k = 2 * m + 1;

    vector<vector<int>> filter(k, vector<int>(k));
    vector<vector<int>> grid(n, vector<int>(n));
    vector<vector<long long>> result(n, vector<long long>(n, 0));

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            cin >> filter[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long sum = 0;

            for (int p = -m; p <= m; p++) {
                for (int q = -m; q <= m; q++) {
                    int x = i + p;
                    int y = j + q;

                    if (x >= 0 && x < n && y >= 0 && y < n) {
                        sum += 1LL * grid[x][y] * filter[p + m][q + m];
                    }
                }
            }

            result[i][j] = sum;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << result[i][j] << (j == n - 1 ? '\n' : ' ');
        }
    }

    return 0;
}