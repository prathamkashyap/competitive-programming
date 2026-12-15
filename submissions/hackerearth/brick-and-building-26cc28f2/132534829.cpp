#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    const int mx = 100000;
    vector<int> freq(mx + 1, 0);

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        ++freq[x];
    }

    vector<int> ans(mx + 1, 0);

    for (int k = 1; k <= mx; ++k) {
        for (int j = k; j <= mx; j += k) {
            ans[k] += freq[j];
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int k;
        cin >> k;
        cout << (k <= mx ? ans[k] : 0) << '\n';
    }

    return 0;
}