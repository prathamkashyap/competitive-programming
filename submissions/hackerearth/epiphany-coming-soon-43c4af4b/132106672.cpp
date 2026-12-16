#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<pair<ll, int>> a(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i].first;
        a[i].second = i + 1;
    }

    sort(a.begin(), a.end(), [](const auto& x, const auto& y) {
        return x.first > y.first;
    });

    for (int i = 0; i < k; ++i) {
        if (i)
            cout << ' ';
        cout << a[i].second;
    }

    cout << '\n';

    return 0;
}