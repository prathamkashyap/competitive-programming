#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string time;
    cin >> time;

    int h = stoi(time.substr(0, 2));
    int m = stoi(time.substr(3, 2));

    int minutes = h * 60 + m;

    cout << (11 * minutes) / 720 + 1 << '\n';

    return 0;
}