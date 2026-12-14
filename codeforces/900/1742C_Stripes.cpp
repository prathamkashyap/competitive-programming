#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
    vector<string> grid(8);
    for (int r = 0; r < 8; ++r) {
        cin >> grid[r];
    }

    bool red_full_row = false;
    for (int r = 0; r < 8; ++r) {
        if (grid[r] == "RRRRRRRR") {
            red_full_row = true;
            break;
        }
    }

    cout << (red_full_row ? 'R' : 'B') << '\n';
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
