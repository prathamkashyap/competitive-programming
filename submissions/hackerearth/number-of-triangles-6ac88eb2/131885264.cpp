#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

void solve() {
    int n, b1, b2;
    cin >> n >> b1 >> b2;

    vector<bool> white(n + 1, true);

    white[b1] = false;
    white[b2] = false;

    int e = 0;
    int c = 0;

    // Number of polygon edges having two white endpoints.
    for (int i = 1; i <= n; ++i) {
        int j = (i == n ? 1 : i + 1);

        if (white[i] && white[j])
            ++e;
    }

    // Number of three consecutive white vertices.
    for (int i = 1; i <= n; ++i) {
        int l = (i == 1 ? n : i - 1);
        int r = (i == n ? 1 : i + 1);

        if (white[l] && white[i] && white[r])
            ++c;
    }

    ll w = n - 2;

    ll ans = 1LL * e * (w - 2) - c;

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}