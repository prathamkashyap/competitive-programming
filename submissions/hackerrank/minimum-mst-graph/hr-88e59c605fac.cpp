#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll minimumWeight(ll n, ll m, ll s) {
    ll core = (n - 1) * (n - 2) / 2;

    if (m <= core + 1) {
        return s + m - n + 1;
    }

    ll unbalanced = core + (s - n + 2) * (m - core);

    ll base = s / (n - 1);
    ll larger = s % (n - 1);
    ll smaller = n - 1 - larger;

    ll midBalanced = base * core
                   + (base + larger) * (m - core);

    ll balanced;

    if (larger > 0) {
        ll lowEdges = smaller * (smaller + 1) / 2;

        balanced = base * lowEdges
                 + (base + 1) * (m - lowEdges);
    } else {
        balanced = base * m;
    }

    return min({unbalanced, midBalanced, balanced});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int g;
    cin >> g;

    while (g--) {
        ll n, m, s;
        cin >> n >> m >> s;

        cout << minimumWeight(n, m, s) << '\n';
    }

    return 0;
}
