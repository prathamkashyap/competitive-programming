#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        int count[2] = {0, 0};

        for (int i = 0; i < N; i++) {
            int x;
            cin >> x;
            count[x % 2]++;
        }

        int odd = 0;

        if (count[0] % 2 != 0)
            odd++;

        if (count[1] % 2 != 0)
            odd++;

        cout << (odd <= 1 ? 1 : 0) << '\n';
    }

    return 0;
}