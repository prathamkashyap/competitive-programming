#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <utility>

using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;
const ll INV3 = 333333336LL;

ll c2(ll x) {
    return x * (x - 1) / 2 % MOD;
}

ll c3(ll x) {
    return c2(x) * ((x - 2 + MOD) % MOD) % MOD * INV3 % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> a(n);
    vector<pair<ll, int>> order(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        order[i] = {a[i], i};
    }

    sort(order.begin(), order.end());

    set<int> active = {-1, n};

    ll sum = c2(n + 1);
    ll answer = 0;

    for (const auto& [value, pos] : order) {
        auto it = active.lower_bound(pos);

        int r = *it;
        int l = *prev(it);

        sum = (sum - c2(r - l) + MOD) % MOD;

        ll left = pos - l;
        ll right = r - pos;

        ll count = sum * left % MOD * right % MOD;

        count = (count + left * c3(right + 1)) % MOD;
        count = (count + right * c3(left + 1)) % MOD;

        answer = (answer + value % MOD * count) % MOD;

        active.insert(pos);

        sum = (sum + c2(left) + c2(right)) % MOD;
    }

    cout << answer << '\n';

    return 0;
}
