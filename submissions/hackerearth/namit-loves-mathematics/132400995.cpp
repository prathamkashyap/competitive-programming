#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;
const ll INV2 = 500000004;

ll modPow(ll a, ll b) {
    ll ans = 1;

    while (b > 0) {
        if (b & 1)
            ans = ans * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n), b(n);

    for (int &x : a)
        cin >> x;

    for (int &x : b)
        cin >> x;

    ll invM = modPow(m, MOD - 2);
    ll pref = 1, ans = 0;

    for (int i = 0; i < n; ++i) {
        ll eq = 0, gt = 0;

        if (a[i] != 0 && b[i] != 0) {
            eq = (a[i] == b[i]);
            gt = (a[i] > b[i]);
        } else if (a[i] == 0 && b[i] == 0) {
            eq = invM;
            gt = (m - 1LL) * invM % MOD * INV2 % MOD;
        } else if (a[i] == 0) {
            eq = invM;
            gt = (m - b[i]) * invM % MOD;
        } else {
            eq = invM;
            gt = (a[i] - 1LL) * invM % MOD;
        }

        ans = (ans + pref * gt) % MOD;
        pref = pref * eq % MOD;
    }

    cout << ans << '\n';

    return 0;
}