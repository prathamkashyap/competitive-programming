#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    vector<int> freq(26, 0);

    for (char c : s)
        ++freq[c - 'a'];

    for (char c : t)
        ++freq[c - 'a'];

    int ans = 0;
    bool odd = false;

    for (int x : freq) {
        ans += (x / 2) * 2;

        if (x % 2 == 1)
            odd = true;
    }

    if (odd)
        ++ans;

    cout << ans << '\n';

    return 0;
}