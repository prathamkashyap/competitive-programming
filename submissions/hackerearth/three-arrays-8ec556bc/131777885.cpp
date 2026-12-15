#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

ll getMin(ll l, ll r, int rem, int m) {
    ll x = l + (rem - l % m + m) % m;
    return x <= r ? x : -1;
}

void solve() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<int> a(n), b(n), c(n);

    for (int i = 0; i < n; ++i)
        cin >> a[i] >> b[i] >> c[i];

    ll lx, rx, ly, ry, lz, rz;
    cin >> lx >> rx;
    cin >> ly >> ry;
    cin >> lz >> rz;

    vector<int> cnt(m * m * m, 0);

    for (int i = 0; i < n; ++i) {
        int id = (a[i] % m) * m * m + (b[i] % m) * m + (c[i] % m);
        ++cnt[id];
    }

    ll ax = -1, ay = -1, az = -1;

    for (int x = 0; x < m; ++x) {
        ll vx = getMin(lx, rx, x, m);
        if (vx == -1)
            continue;

        for (int y = 0; y < m; ++y) {
            ll vy = getMin(ly, ry, y, m);
            if (vy == -1)
                continue;

            for (int z = 0; z < m; ++z) {
                ll vz = getMin(lz, rz, z, m);
                if (vz == -1)
                    continue;

                int cur = 0;

                for (int i = 0; i < m; ++i) {
                    for (int j = 0; j < m; ++j) {
                        for (int p = 0; p < m; ++p) {
                            int id = i * m * m + j * m + p;

                            if ((x * i + y * j - z * p) % m == 0)
                                cur += cnt[id];
                        }
                    }
                }

                if (cur == k) {
                    if (ax == -1 ||
                        vx < ax ||
                        (vx == ax && vy < ay) ||
                        (vx == ax && vy == ay && vz < az)) {
                        ax = vx;
                        ay = vy;
                        az = vz;
                    }
                }
            }
        }
    }

    if (ax == -1)
        cout << -1 << '\n';
    else
        cout << ax << ' ' << ay << ' ' << az << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}