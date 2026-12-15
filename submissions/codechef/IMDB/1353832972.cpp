#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        long long X;
        cin >> N >> X;

        long long answer = 0;

        for (int i = 0; i < N; i++) {
            long long S, R;
            cin >> S >> R;

            if (S <= X) {
                answer = max(answer, R);
            }
        }

        cout << answer << '\n';
    }

    return 0;
}