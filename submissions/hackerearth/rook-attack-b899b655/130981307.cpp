#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<long long>> a(n, vector<long long>(m));
    vector<long long> rowSum(n, 0);
    vector<long long> colSum(m, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];

            rowSum[i] += a[i][j];
            colSum[j] += a[i][j];
        }
    }

    long long best = -(1LL << 60);
    int bestRow = 0;
    int bestCol = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            long long current =
                rowSum[i] + colSum[j] - 2 * a[i][j];

            // Tie-breaking:
            // smallest row first, then smallest column.
            if (current > best) {
                best = current;
                bestRow = i;
                bestCol = j;
            }
        }
    }

    cout << bestRow + 1 << ' ' << bestCol + 1 << '\n';

    return 0;
}