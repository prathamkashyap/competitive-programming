#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        unsigned long long N;
        cin >> N;

        int bits = 0;

        while (N && bits < 2) {
            N &= (N - 1);
            ++bits;
        }

        cout << (bits == 2 ? 1 : 0) << '\n';
    }

    return 0;
}