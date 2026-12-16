#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        int best = 0, idx = 1;
        for (int i = 1; i <= n; i++) {
            long long a;
            cin >> a;
            int rounds = (a + m - 1) / m;   // ceil(a / m)
            if (rounds >= best) {           // >= so ties go to the later index
                best = rounds;
                idx = i;
            }
        }
        cout << idx << "\n";
    }
    return 0;
}