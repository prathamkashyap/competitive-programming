#include <iostream>
#include <string>

using namespace std;

string normalize(const string& s) {
    size_t pos = s.find_first_not_of('0');
    return (pos == string::npos) ? "0" : s.substr(pos);
}

void solve() {
    string n, m;
    cin >> n >> m;

    n = normalize(n);
    m = normalize(m);

    if (n == m || (n == "2" && m == "4") || (n == "4" && m == "2")) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
