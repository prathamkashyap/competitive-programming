#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

void solve() {
    int m, n, p;
    cin >> m >> n >> p;

    vector<vector<int>> a(m, vector<int>(n));

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j)
            cin >> a[i][j];
    }

    ll ans = 0;

    for (int top = 0; top < m; ++top) {
        vector<int> col(n, 0);

        for (int bottom = top; bottom < m; ++bottom) {

            for (int j = 0; j < n; ++j)
                col[j] += a[bottom][j];

            vector<ll> freq(p, 0);

            int rem = 0;
            freq[0] = 1;

            for (int j = 0; j < n; ++j) {
                rem = (rem + col[j]) % p;

                ans += freq[rem];
                ++freq[rem];
            }
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}