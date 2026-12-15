#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        int ans = (1 << 30) - 1;

        for (int i = 0; i < N; i++) {
            int x;
            cin >> x;
            ans &= x;
        }

        for (int i = 0; i < N; i++) {
            int x;
            cin >> x;
            ans &= x;
        }

        cout << ans << '\n';
    }

    return 0;
}