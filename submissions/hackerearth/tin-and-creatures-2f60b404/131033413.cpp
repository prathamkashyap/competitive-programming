#include <iostream>
#include <numeric>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll a, b;
        cin >> a >> b;

        ll g = gcd(a, b);

        cout << b / g << ' ' << a / g << '\n';
    }

    return 0;
}