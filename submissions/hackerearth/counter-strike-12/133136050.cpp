#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n, m, d;
        cin >> n >> m >> d;

        vector<pair<int, int>> loc(n), targets(m);

        for (int i = 0; i < n; i++)
            cin >> loc[i].first >> loc[i].second;

        for (int i = 0; i < m; i++)
            cin >> targets[i].first >> targets[i].second;

        int cnt = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int dist = abs(targets[i].first - loc[j].first)
                         + abs(targets[i].second - loc[j].second);

                if (dist <= d) {
                    cnt++;
                    break;
                }
            }
        }

        cout << (cnt > m / 2 ? "YES" : "NO") << '\n';
    }

    return 0;
}