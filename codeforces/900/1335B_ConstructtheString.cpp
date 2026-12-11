#include <iostream>
#include <string>

using namespace std;

void solve() {
    int n, a, b;
    cin >> n >> a >> b;

    string cycle(a, 'a');
    for (int i = 0; i < b; ++i) {
        cycle[i] = static_cast<char>('a' + i);
    }
    char filler = static_cast<char>('a' + b - 1);
    for (int i = b; i < a; ++i) {
        cycle[i] = filler;
    }

    string ans;
    ans.reserve(n);
    for (int i = 0; i < n; ++i) {
        ans.push_back(cycle[i % a]);
    }

    cout << ans << '\n';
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
