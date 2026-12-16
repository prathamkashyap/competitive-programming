#include <iostream>

using namespace std;
using ll = long long;

int digitSum(ll x) {
    int sum = 0;

    while (x > 0) {
        sum += x % 10;
        x /= 10;
    }

    return sum;
}

void solve() {
    ll n;
    cin >> n;

    while (digitSum(n) % 4 != 0)
        n++;

    cout << n << '\n';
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