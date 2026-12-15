#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, M, K;
        cin >> N >> M >> K;

        if (N + K <= M) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}