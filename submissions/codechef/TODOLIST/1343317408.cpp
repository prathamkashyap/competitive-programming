#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        int ans = 0;

        for (int i = 0; i < N; i++) {
            int difficulty;
            cin >> difficulty;

            if (difficulty >= 1000)
                ans++;
        }

        cout << ans << '\n';
    }

    return 0;
}