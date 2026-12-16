#include <iostream>
#include <vector>
#include <string>

using namespace std;

using ll = long long;

void solve() {
    int n;
    ll k;

    cin >> n >> k;

    string s;
    cin >> s;

    vector<ll> suff(n);

    ll rem = 0;
    ll p10 = 1;

    for (int i = n - 1; i >= 0; --i) {
        rem = ((s[i] - '0') * p10 + rem) % k;
        suff[i] = rem;
        p10 = (p10 * 10) % k;
    }

    ll prefXor = s[0] - '0';
    ll bestXor = -1;
    int ans = -1;

    for (int i = 1; i < n; ++i) {
        if (suff[i] == 0 && s[i] != '0') {
            if (prefXor > bestXor) {
                bestXor = prefXor;
                ans = i;
            }
        }

        prefXor ^= (s[i] - '0');
    }

    if (ans == -1)
        cout << -1 << '\n';
    else
        cout << s.substr(ans) << '\n';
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