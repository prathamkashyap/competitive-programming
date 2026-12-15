#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

vector<int> zFunction(const string& s) {
    int n = (int)s.size();
    vector<int> z(n, 0);

    int l = 0, r = 0;

    for (int i = 1; i < n; ++i) {
        if (i < r) {
            z[i] = min(r - i, z[i - l]);
        }

        while (i + z[i] < n &&
               s[z[i]] == s[i + z[i]]) {
            ++z[i];
        }

        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    return z;
}

void virusIndices(string p, string v) {
    int n = (int)p.size();
    int m = (int)v.size();

    if (m > n) {
        cout << "No Match!\n";
        return;
    }

    // Longest matching prefixes at each patient position.
    vector<int> forward =
        zFunction(v + "#" + p);

    // Reverse both strings to find matching suffixes.
    reverse(p.begin(), p.end());
    reverse(v.begin(), v.end());

    vector<int> backward =
        zFunction(v + "#" + p);

    reverse(p.begin(), p.end());
    reverse(v.begin(), v.end());

    bool found = false;

    for (int i = 0; i <= n - m; ++i) {
        int prefix = min(m, forward[m + 1 + i]);

        // The matching suffix corresponds to the reversed
        // patient window starting at n - (i + m).
        int reversedStart = n - (i + m);
        int suffix = min(
            m,
            backward[m + 1 + reversedStart]
        );

        if (prefix + suffix >= m - 1) {
            if (found) {
                cout << ' ';
            }

            cout << i;
            found = true;
        }
    }

    if (!found) {
        cout << "No Match!";
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string p, v;
        cin >> p >> v;

        virusIndices(p, v);
    }

    return 0;
}
