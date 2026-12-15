#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long l;
    if (!(cin >> n >> l >> m)) return 0;

    int validStreak = 0;
    long long ways = 0;

    for (int i = 0; i < n; ++i) {
        long long val;
        cin >> val;

        if (val <= l) {
            ++validStreak;
            if (validStreak >= m) {
                ++ways;
            }
        } else {
            validStreak = 0;
        }
    }

    cout << ways << '\n';

    return 0;
}
