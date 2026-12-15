#include <iostream>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        long long res = 1;

        for (int i = 2; i <= N; i++) {
            res *= i;
        }

        cout << res << '\n';
    }

    return 0;
}