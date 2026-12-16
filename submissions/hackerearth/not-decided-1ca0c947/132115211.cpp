#include <iostream>
#include <set>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    set<ll> s;

    while (n--) {
        ll x;
        cin >> x;

        auto it = s.lower_bound(x);

        ll left = -1;
        ll right = -1;

        if (it != s.begin()) {
            auto p = it;
            --p;
            left = *p;
        }

        if (it != s.end())
            right = *it;

        cout << left << ' ' << right << '\n';

        s.insert(x);
    }

    return 0;
}