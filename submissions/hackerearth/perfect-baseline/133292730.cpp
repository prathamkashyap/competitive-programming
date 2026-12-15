#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<string> names(n);
    for (int i = 0; i < n; ++i) {
        cin >> names[i];
    }

    string s(k, 'a');

    for (int j = 0; j < k; ++j) {
        long long best_cost = numeric_limits<long long>::max();
        char best_ch = 'a';

        for (char c = 'a'; c <= 'z'; ++c) {
            long long cost = 0;
            for (int i = 0; i < n; ++i) {
                cost += abs(static_cast<int>(names[i][j]) - static_cast<int>(c));
            }
            // Strictly '<' ensures the lexicographically smallest 'c' wins on ties
            if (cost < best_cost) {
                best_cost = cost;
                best_ch = c;
            }
        }

        s[j] = best_ch;
    }

    cout << s << '\n';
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
