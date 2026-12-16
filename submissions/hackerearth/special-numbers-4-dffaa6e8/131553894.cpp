#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    ll k;
    cin >> k;

    ll cnt = 4;
    int len = 1;

    while (k > cnt) {
        k -= cnt;
        cnt *= 4;
        len++;
    }

    ll x = k - 1;
    string s;

    for (int i = 0; i < len; i++) {
        s += char('a' + x % 4);
		x /= 4;
    }

	reverse(s.begin(), s.end());

	cout << s;

    for (int i = len - 1; i >= 0; i--)
        cout << s[i];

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