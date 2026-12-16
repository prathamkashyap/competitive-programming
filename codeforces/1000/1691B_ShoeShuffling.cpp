#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<long long> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }

    vector<int> p(n);
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && s[j] == s[i]) {
            ++j;
        }

        // Contiguous block of equal shoe sizes is [i, j - 1]
        if (j - i == 1) {
            cout << -1 << '\n';
            return;
        }

        // Cyclic shift by 1 within [i, j - 1] (1-indexed output)
        for (int k = i; k < j - 1; ++k) {
            p[k] = k + 2;
        }
        p[j - 1] = i + 1;

        i = j;
    }

    for (int k = 0; k < n; ++k) {
        cout << p[k] << (k + 1 == n ? '\n' : ' ');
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
