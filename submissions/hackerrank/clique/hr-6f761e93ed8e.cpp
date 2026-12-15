#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll turan(int n, int k) {
    ll q = n / k;
    ll r = n % k;

    ll sum = r * (q + 1) * (q + 1)
           + (k - r) * q * q;

    return (1LL * n * n - sum) / 2;
}

int clique(int n, int m) {
    int low = 1;
    int high = n;

    if (1LL * n * (n - 1) / 2 < m) {
        return n + 1;
    }

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (turan(n, mid) >= m) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    return low;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        cout << clique(n, m) << '\n';
    }

    return 0;
}
