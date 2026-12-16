
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> a(n);
    ll sum = 0;

    for (ll &x : a) {
        cin >> x;
        sum += x;
    }

    cout << sum << '\n';

    return 0;
}
