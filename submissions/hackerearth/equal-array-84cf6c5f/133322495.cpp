#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<long long> a(n);
    long long total_sum = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total_sum += a[i];
    }

    long long prefix_sum = 0;
    long long min_x = LLONG_MAX;

    for (int j = 0; j < n - 1; ++j) {
        prefix_sum += a[j];
        long long suffix_sum = total_sum - prefix_sum;
        if (suffix_sum >= prefix_sum) {
            min_x = min(min_x, suffix_sum - prefix_sum);
        }
    }

    if (min_x == LLONG_MAX) {
        cout << -1 << '\n';
    } else {
        cout << min_x << '\n';
    }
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
