#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    vector<vector<int>> diff(31, vector<int>(n + 1));

    while (q--) {
        int l, r, v;
        cin >> l >> r >> v;

        --l;
        --r;

        for (int b = 0; b < 31; b++) {
            if ((v & (1 << b)) == 0) {
                diff[b][l]++;

                if (r + 1 < n)
                    diff[b][r + 1]--;
            }
        }
    }

    for (int b = 0; b < 31; b++) {
        int cur = 0;

        for (int i = 0; i < n; i++) {
            cur += diff[b][i];

            if (cur > 0)
                a[i] &= ~(1 << b);
        }
    }

    for (int i = 0; i < n; i++) {
        cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}