#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;

    unordered_set<string> s;

    for (int i = 0; i < n; ++i) {
        int p;
        cin >> p;

        for (int j = 0; j < p; ++j) {
            string x;
            cin >> x;
            s.insert(x);
        }
    }

    cout << (s.size() >= k ? "Yes" : "No") << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}