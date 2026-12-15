#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int x, y;
    long long p;
    cin >> x >> y >> p;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long dist = max(abs(i - x), abs(j - y));
            long long power = max(0LL, p - dist);

            cout << power << (j == n - 1 ? '\n' : ' ');
        }
    }

    return 0;
}