#include <iostream>
#include <numeric>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    ll num = 1;
    ll den = 1;

    for (int i = 0; i < n; ++i) {
        ll a, b;
        cin >> a >> b;

        num *= a;
        den *= b;

        ll g = gcd(num, den);

        num /= g;
        den /= g;
    }

    cout << num << ' ' << den << '\n';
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