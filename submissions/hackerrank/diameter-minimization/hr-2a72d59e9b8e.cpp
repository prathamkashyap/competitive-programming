#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int n, m;

int normalize(ll x) {
    x %= n;
    if (x < 0) x += n;
    return x;
}

int diameter(int type) {
    if (n == 1) return 0;
    if (m == 1) return n - 1;

    ll power = 1;
    int d = 0;

    while (power < n) {
        power *= m;
        d++;
    }

    int limit = d - 1;

    for (int u = 0; u < n; u++) {
        vector<pair<int, int>> intervals;
        intervals.push_back({u, u});

        ll start = u;
        ll len = 1;

        for (int k = 1; k <= limit; k++) {
            if (type == 0) {
                start = normalize(start * m);
            } else {
                start = normalize(-1LL * m * (start + len));
            }

            len *= m;

            ll end = start + len - 1;

            if (end < n) {
                intervals.push_back({(int)start, (int)end});
            } else {
                intervals.push_back({(int)start, n - 1});
                intervals.push_back({0, (int)(end - n)});
            }
        }

        sort(intervals.begin(), intervals.end());

        int reach = -1;

        for (auto [l, r] : intervals) {
            if (l > reach + 1)
                break;

            reach = max(reach, r);
        }

        if (reach < n - 1)
            return d;
    }

    return limit;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    if (n == 1) {
        cout << 0 << '\n';

        for (int j = 0; j < m; j++) {
            cout << 0 << (j + 1 == m ? '\n' : ' ');
        }

        return 0;
    }

    if (m == 1) {
        cout << n - 1 << '\n';

        for (int i = 0; i < n; i++) {
            cout << (i + 1) % n << '\n';
        }

        return 0;
    }

    if (m >= n - 1) {
        cout << 1 << '\n';

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cout << (i + 1 + j % (n - 1)) % n
                     << (j + 1 == m ? '\n' : ' ');
            }
        }

        return 0;
    }

    int d1 = diameter(0);
    int d2 = diameter(1);

    int type = d1 <= d2 ? 0 : 1;

    cout << min(d1, d2) << '\n';

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int v;

            if (type == 0) {
                v = normalize(1LL * i * m + j);
            } else {
                v = normalize(-1LL * i * m - j - 1);
            }

            cout << v << (j + 1 == m ? '\n' : ' ');
        }
    }

    return 0;
}
