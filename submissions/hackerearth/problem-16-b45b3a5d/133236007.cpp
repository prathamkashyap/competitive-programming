#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    vector<long long> s(4), d(4), f(4), c(4);

    for (int i = 0; i < 4; ++i) cin >> s[i];
    for (int i = 0; i < 4; ++i) cin >> d[i];
    for (int i = 0; i < 4; ++i) cin >> f[i];
    for (int i = 0; i < 4; ++i) cin >> c[i];

    long long flashScore = 0, ciscoScore = 0;
    long long flashTime = 0, ciscoTime = 0;

    for (int i = 0; i < 4; ++i) {
        long long minScore = s[i] / 2;

        flashScore += max(minScore, s[i] - d[i] * f[i]);
        ciscoScore += max(minScore, s[i] - d[i] * c[i]);

        flashTime = max(flashTime, f[i]);
        ciscoTime = max(ciscoTime, c[i]);
    }

    if (flashScore > ciscoScore) {
        cout << "Flash\n";
    } else if (ciscoScore > flashScore) {
        cout << "Cisco\n";
    } else {
        if (flashTime < ciscoTime) {
            cout << "Flash\n";
        } else if (ciscoTime < flashTime) {
            cout << "Cisco\n";
        } else {
            cout << "Tie\n";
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
