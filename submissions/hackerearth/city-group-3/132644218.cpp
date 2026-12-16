#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> group(n + 1);

    for (int i = 1; i <= k; i++) {
        int s;
        cin >> s;

        while (s--) {
            int city;
            cin >> city;
            group[city] = i;
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int x, y;
        cin >> x >> y;

        int dist = abs(group[x] - group[y]);

        cout << min(dist, k - dist) << '\n';
    }

    return 0;
}