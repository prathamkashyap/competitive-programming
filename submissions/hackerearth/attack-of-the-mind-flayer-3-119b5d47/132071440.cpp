#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<ll> a(n + 1), b(m + 1);

        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        for (int i = 1; i <= m; ++i)
            cin >> b[i];

        vector<int> ans(n + 1, -1);

        for (int day = 1; day <= m; ++day) {
            for (int j = day; j <= n; j += day) {
                if (ans[j] != -1)
                    continue;

                if (b[day] >= a[j])
                    ans[j] = day;
            }
        }

        for (int i = 1; i <= n; ++i)
            cout << ans[i] << '\n';
    }

    return 0;
}