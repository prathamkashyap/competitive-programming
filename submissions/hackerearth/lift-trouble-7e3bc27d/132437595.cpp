#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

void solve() {
    int n;
    ll P, W;
    cin >> n >> P >> W;

    vector<int> cnt(n + 1);

    for (int i = 1; i < n; ++i)
        cin >> cnt[i];

    vector<vector<int>> dest(n + 1), wt(n + 1);

    for (int i = 1; i < n; ++i) {
        dest[i].resize(cnt[i]);
        wt[i].resize(cnt[i]);

        for (int &x : dest[i])
            cin >> x;

        for (int &x : wt[i])
            cin >> x;
    }

    vector<ll> outP(n + 1, 0), outW(n + 1, 0);

    ll curP = 0, curW = 0;
    int ans = n;

    for (int i = 1; i < n; ++i) {
        curP -= outP[i];
        curW -= outW[i];

        for (int j = 0; j < cnt[i]; ++j) {
            ++curP;
            curW += wt[i][j];

            outP[dest[i][j]]++;
            outW[dest[i][j]] += wt[i][j];

            if (curP > P || curW > W) {
                ans = i;
                break;
            }
        }

        if (ans == i)
            break;
    }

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