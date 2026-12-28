#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }
    sort(b.begin(), b.end());

    // Smallest D such that D * (D + 2) >= 4 * n guarantees that all n smallest
    // pairwise XORs appear among pairs with 1 <= j - i <= D.
    int D = 1;
    while (D * (D + 2) < 4 * n) {
        ++D;
    }
    D = min(D, n - 1);

    vector<int> cand;
    cand.reserve(n * D);

    vector<int> ans;
    ans.reserve(64);
    ans.push_back(b[n - 1] - b[0]);

    while (b[n - 1] != b[0]) {
        cand.clear();
        for (int i = 0; i < n; ++i) {
            int limit = min(n, i + D + 1);
            for (int j = i + 1; j < limit; ++j) {
                cand.push_back(b[i] ^ b[j]);
            }
        }

        nth_element(cand.begin(), cand.begin() + n, cand.end());
        copy(cand.begin(), cand.begin() + n, b.begin());
        sort(b.begin(), b.end());
        ans.push_back(b[n - 1] - b[0]);
    }

    int limit = static_cast<int>(ans.size());
    while (q--) {
        int x;
        cin >> x;
        cout << (x < limit ? ans[x] : 0) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }

    return 0;
}
