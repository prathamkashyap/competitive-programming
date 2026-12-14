#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

void solve() {
    int n;
    long long p;
    cin >> n >> p;

    vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    vector<pair<long long, long long>> sharers(n);
    for (int i = 0; i < n; ++i) {
        sharers[i] = {b[i], a[i]};
    }

    sort(sharers.begin(), sharers.end());

    long long total_cost = p;
    long long remaining = n - 1;

    for (int i = 0; i < n && remaining > 0; ++i) {
        long long share_cost = sharers[i].first;
        long long capacity = sharers[i].second;

        if (share_cost >= p) {
            break;
        }

        long long notified = min(remaining, capacity);
        total_cost += notified * share_cost;
        remaining -= notified;
    }

    total_cost += remaining * p;
    cout << total_cost << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
