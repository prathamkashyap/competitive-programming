
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int ans = 0;

        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;

            int cnt = 0;

            while (x % 2 == 0) {
                cnt++;
                x /= 2;
            }

            ans ^= (cnt % 2);
        }

        cout << (ans ? "Charlie" : "Alan") << '\n';
    }

    return 0;
}
