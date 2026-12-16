#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
    string s;
    if (!(cin >> s)) return;

    int n = static_cast<int>(s.size());
    if (n < 2) {
        cout << "No\n";
        return;
    }

    vector<int> mis;
    for (int k = 0; k < n / 2; ++k) {
        if (s[k] != s[n - 1 - k]) {
            mis.push_back(k);
            if (mis.size() > 2) {
                cout << "No\n";
                return;
            }
        }
    }

    if (mis.empty()) {
        cout << "Yes\n";
    } else if (mis.size() == 1) {
        int l = mis[0];
        int r = n - 1 - l;
        int mid = n / 2;
        if (n % 2 == 1 && (s[mid] == s[l] || s[mid] == s[r])) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    } else {
        int l1 = mis[0], r1 = n - 1 - l1;
        int l2 = mis[1], r2 = n - 1 - l2;
        if ((s[l1] == s[l2] && s[r1] == s[r2]) ||
            (s[l1] == s[r2] && s[r1] == s[l2])) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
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
