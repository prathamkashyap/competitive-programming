#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

long long min_dist_to_array(const vector<long long>& a, long long m) {
    auto it = lower_bound(a.begin(), a.end(), m);
    long long d = -1;

    if (it != a.end()) {
        d = llabs(*it - m);
    }
    if (it != a.begin()) {
        long long prev_d = llabs(*prev(it) - m);
        d = (d == -1) ? prev_d : min(d, prev_d);
    }
    return d;
}

long long sherlockAndMinimax(vector<long long> arr, long long p, long long q) {
    sort(arr.begin(), arr.end());
    arr.erase(unique(arr.begin(), arr.end()), arr.end());

    vector<long long> candidates = {p, q};
    int n = static_cast<int>(arr.size());

    for (int i = 0; i + 1 < n; ++i) {
        long long mid = arr[i] + (arr[i + 1] - arr[i]) / 2;
        if (mid >= p && mid <= q) {
            candidates.push_back(mid);
        }
        if (mid + 1 >= p && mid + 1 <= q) {
            candidates.push_back(mid + 1);
        }
    }

    sort(candidates.begin(), candidates.end());
    candidates.erase(unique(candidates.begin(), candidates.end()), candidates.end());

    long long best_dist = -1;
    long long best_m = p;

    for (long long m : candidates) {
        long long d = min_dist_to_array(arr, m);
        if (d > best_dist) {
            best_dist = d;
            best_m = m;
        }
    }

    return best_m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> arr(n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    long long p, q;
    cin >> p >> q;

    cout << sherlockAndMinimax(arr, p, q) << '\n';
    return 0;
}
