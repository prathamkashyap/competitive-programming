#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x;

    while (cin >> x && x != 42)
        cout << x << '\n';

    return 0;
}