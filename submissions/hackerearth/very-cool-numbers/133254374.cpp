#include <iostream>
#include <vector>

using namespace std;

constexpr int MAX_R = 100000;
constexpr int MAX_COOL = 8;

int getCoolness(int x) {
    int count = 0;
    while (x >= 5) {
        if ((x & 7) == 5) { // 5 in binary is 101
            ++count;
        }
        x >>= 1;
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // pref[k][x] = count of numbers in [1, x] with coolness >= k
    vector<vector<int>> pref(MAX_COOL + 1, vector<int>(MAX_R + 1, 0));

    for (int x = 1; x <= MAX_R; ++x) {
        int c = getCoolness(x);
        for (int k = 1; k <= MAX_COOL; ++k) {
            pref[k][x] = pref[k][x - 1] + (c >= k ? 1 : 0);
        }
    }

    int t;
    if (cin >> t) {
        while (t--) {
            int r, k;
            cin >> r >> k;
            if (k > MAX_COOL) {
                cout << 0 << '\n';
            } else {
                cout << pref[k][r] << '\n';
            }
        }
    }

    return 0;
}
