#include <iostream>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll C;
    cin >> C;

    int b = 0;
    ll x = C;

    while (x >>= 1)
        ++b;

    ll a = 1LL << b;

    for (int i = 0; i < b; ++i) {
        if (((C >> i) & 1LL) == 0)
            a |= 1LL << i;
    }

    ll bb = a ^ C;

    cout << a * bb << '\n';

    return 0;
}