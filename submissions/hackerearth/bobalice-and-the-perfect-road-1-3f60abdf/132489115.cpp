#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long s, x;
        int n;
        cin >> s >> x >> n;

        long long mx = -1;
        int idx = 0, cnt = 0;

        for (int i = 1; i <= n; ++i) {
            long long v;
            cin >> v;

            if (v > mx) {
                mx = v;
                idx = i;
                cnt = 1;
            } else if (v == mx) {
                ++cnt;
            }
        }

        if (cnt > 1)
            cout << "Many Roads\n";
        else
            cout << idx << '\n';
    }

    return 0;
}