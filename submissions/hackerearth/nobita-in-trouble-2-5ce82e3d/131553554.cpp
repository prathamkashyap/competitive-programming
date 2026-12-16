#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    ll p[40];
    p[0] = 1;

    for (int i = 1; i < 40; i++)
        p[i] = p[i - 1] * 3;

    int cnt = 0;

    for (int i = 0; i < 40; i++) {
        if ((n >> i) & 1LL)
            cnt++;
    }

    cout << cnt << '\n';

    bool first = true;

    for (int i = 0; i < 40; i++) {
        if ((n >> i) & 1LL) {
            if (!first)
                cout << ' ';

            cout << p[i];
            first = false;
        }
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}