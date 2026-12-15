#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> row(n, 0), col(n, 0);
        int total = 0;

        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;

            for (int j = 0; j < n; j++) {
                if (s[j] == '#') {
                    row[i]++;
                    col[j]++;
                    total++;
                }
            }
        }

        if (total % 2 != 0) {
            cout << "NO\n";
            continue;
        }

        int rowSum = 0, colSum = 0;
        bool possible = false;

        for (int i = 0; i < n - 1; i++) {
            rowSum += row[i];
            colSum += col[i];

            if (rowSum == total / 2 || colSum == total / 2) {
                possible = true;
                break;
            }
        }

        cout << (possible ? "YES" : "NO") << '\n';
    }

    return 0;
}