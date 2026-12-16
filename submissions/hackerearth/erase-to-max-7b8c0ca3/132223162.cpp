#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    vector<int> freq(1000001, 0);

    ll sum = 0;
    int mn = 1000001;

    for (int &x : a) {
        cin >> x;
        sum += x;
        ++freq[x];
        mn = min(mn, x);
    }

    ll cost = sum;

    for (int x : a) {
        if (freq[x] > 0) {
            cost = min(cost, 1LL * x * freq[x]);
            freq[x] = 0;
        }
    }

    cout << sum - cost << '\n';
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