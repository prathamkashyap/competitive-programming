#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, X, K;
        cin >> N >> X >> K;

        cout << min(N, K / X) << '\n';
    }

    return 0;
}