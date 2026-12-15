#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    if (N % 4 == 0) {
        N++;
    } else {
        N--;
    }

    cout << N << '\n';

    return 0;
}