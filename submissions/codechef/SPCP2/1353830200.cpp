#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int X, N;
        cin >> X >> N;

        int required = (N + 99) / 100;
        int answer = max(0, required - X);

        cout << answer << '\n';
    }

    return 0;
}