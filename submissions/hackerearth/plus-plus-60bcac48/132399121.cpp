#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Plus {
    int cells[5];
    int values[5];
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    vector<Plus> pluses;

    // Enumerate every valid center.
    for (int i = 1; i < n - 1; i++) {
        for (int j = 1; j < m - 1; j++) {
            Plus p;

            int r[5] = {i - 1, i, i, i, i + 1};
            int c[5] = {j, j - 1, j, j + 1, j};

            for (int k = 0; k < 5; k++) {
                p.cells[k] = r[k] * m + c[k];
                p.values[k] = a[r[k]][c[k]];
            }

            pluses.push_back(p);
        }
    }

    int ans = 0;
    int sz = static_cast<int>(pluses.size());

    // Try every pair of plus signs.
    for (int i = 0; i < sz; i++) {
        for (int j = i + 1; j < sz; j++) {
            bool overlap = false;

            for (int x = 0; x < 5 && !overlap; x++) {
                for (int y = 0; y < 5; y++) {
                    if (pluses[i].cells[x] == pluses[j].cells[y]) {
                        overlap = true;
                        break;
                    }
                }
            }

            if (overlap) {
                continue;
            }

            int sum = 0;

            for (int k = 0; k < 5; k++) {
                sum += pluses[i].values[k] * pluses[j].values[k];
            }

            ans = max(ans, sum);
        }
    }

    cout << ans << '\n';

    return 0;
}