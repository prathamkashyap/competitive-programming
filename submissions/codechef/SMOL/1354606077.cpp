#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long N, K;
        cin >> N >> K;

        if (K == 0) {
            cout << N << '\n';
        } else {
            cout << N % K << '\n';
        }
    }

    return 0;
}