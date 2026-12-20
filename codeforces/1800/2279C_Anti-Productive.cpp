#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    long long l;
    cin >> n >> l;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    sort(a.begin(), a.end());

    // Already no dangerous pairs
    if (a[n - 1] * a[n - 2] < l) {
        cout << 0 << '\n';
        return;
    }

    // suffix[i] = sum of a[i .. n - 2]
    vector<long long> suffix(n, 0);
    for (int i = n - 2; i >= 0; --i) {
        suffix[i] = suffix[i + 1] + a[i];
    }

    long long L = l - 1;
    // Candidate x = 0: decrease a[0 .. n - 2] to 0 and keep a[n - 1] untouched
    long long ans = suffix[0];

    if (L == 0) {
        cout << ans << '\n';
        return;
    }

    // Exact floor(sqrt(L))
    long long sqrt_L = static_cast<long long>(sqrtl(static_cast<long double>(L)));
    while ((sqrt_L + 1) * (sqrt_L + 1) <= L) {
        ++sqrt_L;
    }
    while (sqrt_L * sqrt_L > L) {
        --sqrt_L;
    }

    auto evaluate = [&](long long x) {
        if (x < 1 || x > sqrt_L) {
            return;
        }
        long long y = L / x;  // Largest valid bound on a[n - 1], guaranteed y >= x
        long long cost_last = max(0LL, a[n - 1] - y);
        int p = static_cast<int>(
            upper_bound(a.begin(), a.begin() + (n - 1), x) - a.begin());
        long long cost_rest = suffix[p] - static_cast<long long>(n - 1 - p) * x;
        ans = min(ans, cost_last + cost_rest);
    };

    // Boundary candidates around x_cut = floor(L / a[n - 1]) and [1, floor(sqrt(L))]
    long long x_cut = L / a[n - 1];
    evaluate(1);
    evaluate(x_cut);
    evaluate(x_cut + 1);
    evaluate(sqrt_L);

    // Distinct element values a[i] in [1, floor(sqrt(L))] among the smallest n - 1 elements
    for (int i = 0; i < n - 1 && a[i] <= sqrt_L; ++i) {
        if (i + 1 < n - 1 && a[i] == a[i + 1]) {
            continue;
        }
        long long x = a[i];
        long long y = L / x;
        long long cost_last = max(0LL, a[n - 1] - y);
        long long cost_rest = suffix[i + 1] - static_cast<long long>(n - 2 - i) * x;
        ans = min(ans, cost_last + cost_rest);
    }

    cout << ans << '\n';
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
