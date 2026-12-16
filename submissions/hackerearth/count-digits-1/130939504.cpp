#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int cnt[10] = {};

    for (char c : s)
        cnt[c - '0']++;

    for (int i = 0; i < 10; i++)
        cout << i << ' ' << cnt[i] << '\n';

    return 0;
}