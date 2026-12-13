#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int segments = 0;
    bool in_segment = false;

    for (int i = 0; i < n; ++i) {
        if (a[i] != 0) {
            if (!in_segment) {
                ++segments;
                in_segment = true;
            }
        } else {
            in_segment = false;
        }
    }

    cout << min(segments, 2) << '\n';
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
