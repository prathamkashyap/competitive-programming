#include <iostream>
#include <vector>

using namespace std;

void solve() {
    vector<int> c(4);

    for (int &x : c)
        cin >> x;

    for (int x = 0; x <= 1; ++x) {
        for (int y = 0; y <= 1; ++y) {
            for (int z = 0; z <= 1; ++z) {
                int lhs = c[2 * c[2 * x + y] + z];
                int rhs = c[2 * x + c[2 * y + z]];

                if (lhs != rhs) {
                    cout << "No\n";
                    return;
                }
            }
        }
    }

    cout << "Yes\n";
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