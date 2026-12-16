#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> a(n);

    for (string &s : a)
        cin >> s;

    if (n < 8 || m < 8) {
        cout << 0 << '\n';
        return 0;
    }

    vector<vector<int>> h(n, vector<int>(m, 1));
    vector<vector<int>> v(n, vector<int>(m, 1));

    for (int i = 0; i < n; ++i) {
        for (int j = m - 2; j >= 0; --j) {
            if (a[i][j] != a[i][j + 1])
                h[i][j] = h[i][j + 1] + 1;
        }
    }

    for (int i = n - 2; i >= 0; --i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] != a[i + 1][j])
                v[i][j] = v[i + 1][j] + 1;
        }
    }

    int ans = 0;

    for (int i = 0; i <= n - 8; ++i) {
        for (int j = 0; j <= m - 8; ++j) {
            if (v[i][j] < 8)
                continue;

            bool ok = true;

            for (int r = i; r < i + 8; ++r) {
                if (h[r][j] < 8) {
                    ok = false;
                    break;
                }
            }

            if (ok)
                ++ans;
        }
    }

    cout << ans << '\n';

    return 0;
}