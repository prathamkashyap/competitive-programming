#include <iostream>
#include <vector>
#include <cstdlib>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<pair<int, ll>> pos, neg;
    ll cost = 0;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        cost += llabs(x);

        if (x > 0)
            pos.push_back({i, x});
        else if (x < 0)
            neg.push_back({i, -x});
    }

    int i = 0, j = 0;
    ll moved = 0;

    while (i < (int)pos.size() && j < (int)neg.size()) {
        int p = pos[i].first;
        int q = neg[j].first;

        if (abs(p - q) > k) {
            if (p < q)
                i++;
            else
                j++;

            continue;
        }

        ll x = min(pos[i].second, neg[j].second);

        moved += x;
        pos[i].second -= x;
        neg[j].second -= x;

        if (pos[i].second == 0)
            i++;

        if (neg[j].second == 0)
            j++;
    }

    cout << cost - 2 * moved;

    return 0;
}