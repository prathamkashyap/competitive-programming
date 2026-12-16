#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        int power = 1;

        while (power * 2 <= N) {
            power *= 2;
        }

        cout << power << '\n';
    }

    return 0;
}