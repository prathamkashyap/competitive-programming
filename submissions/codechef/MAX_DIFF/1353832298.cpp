#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, S;
        cin >> N >> S;

        int minimum = max(0, S - N);
        int answer = S - 2 * minimum;

        cout << answer << '\n';
    }

    return 0;
}