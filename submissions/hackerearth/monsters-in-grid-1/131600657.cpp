#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> a(n, vector<int>(m));

    for (auto &row : a)
        for (int &x : row)
            cin >> x;

    if (n > m) {
        vector<vector<int>> b(m, vector<int>(n));

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                b[j][i] = a[i][j];

        a.swap(b);
        swap(n, m);
    }

    int ans = 0;
    int total = 1 << n;

    vector<int> cnt(m);

    for (int mask = 0; mask < total; ++mask) {
        int rows = __builtin_popcount((unsigned)mask);

        if (rows > k)
            continue;

        fill(cnt.begin(), cnt.end(), 0);

        for (int i = 0; i < n; ++i) {
            if (!(mask & (1 << i)))
                continue;

            for (int j = 0; j < m; ++j)
                cnt[j] += a[i][j];
        }

        int need = min(k - rows, m);

        nth_element(cnt.begin(), cnt.begin() + need, cnt.end(), greater<int>());

        int cur = 0;

        for (int j = 0; j < need; ++j)
            cur += cnt[j];

        ans = max(ans, cur);
    }

    cout << ans << '\n';

    return 0;
}