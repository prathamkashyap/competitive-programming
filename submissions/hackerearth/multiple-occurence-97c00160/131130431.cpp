#include <iostream>
#include <unordered_map>
using namespace std;

void solve() {
    int n;
    cin >> n;

    unordered_map<long long, int> first, last;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;

        if (!first.count(x))
            first[x] = i;

        last[x] = i;
    }

    long long ans = 0;

    for (auto &[x, pos] : first)
        ans += last[x] - pos;

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}