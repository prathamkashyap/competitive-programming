#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, c01, c10;
        cin >> n >> c01 >> c10;

        long long freq[2][2] = {};

        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;

            if (i & 1)
                freq[1][x]++;
            else
                freq[0][x]++;
        }

        long long c1 = freq[0][0] * c01 + freq[1][1] * c10;
        long long c2 = freq[0][1] * c10 + freq[1][0] * c01;

        cout << min(c1, c2) << '\n';
    }

    return 0;
}