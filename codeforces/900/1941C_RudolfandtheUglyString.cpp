#include <iostream>
#include <string>

using namespace std;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    int deletions = 0;
    for (int i = 0; i < n; ++i) {
        if (i + 4 < n && s[i] == 'm' && s[i + 1] == 'a' && s[i + 2] == 'p' &&
            s[i + 3] == 'i' && s[i + 4] == 'e') {
            ++deletions;
            i += 4;
        } else if (i + 2 < n &&
                   ((s[i] == 'm' && s[i + 1] == 'a' && s[i + 2] == 'p') ||
                    (s[i] == 'p' && s[i + 1] == 'i' && s[i + 2] == 'e'))) {
            ++deletions;
            i += 2;
        }
    }

    cout << deletions << '\n';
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
