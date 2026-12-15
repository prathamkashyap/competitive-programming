#include <iostream>
#include <string>

using namespace std;

void solve() {
    string s, a, b;
    cin >> s >> a >> b;

    size_t i = s.find(a);

    if (i != string::npos && s.find(b, i + a.size()) != string::npos)
        cout << "YES\n";
    else
        cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--)
        solve();

    return 0;
}