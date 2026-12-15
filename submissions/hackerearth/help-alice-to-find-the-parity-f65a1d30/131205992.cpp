#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, R;
    cin >> L >> R;

    long long odd = (R + 1) / 2 - L / 2;

    cout << (odd % 2 ? "odd" : "even") << '\n';

    return 0;
}