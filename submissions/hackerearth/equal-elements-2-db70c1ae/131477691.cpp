#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    int odd = 0, even = 0;

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;

        if (x & 1)
            ++odd;
        else
            ++even;
    }

    cout << min(odd, even) << '\n';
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