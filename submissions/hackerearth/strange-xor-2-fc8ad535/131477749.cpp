#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, xorSum = 0;
        cin >> n;

        vector<int> a(n);
        long long sum1 = 0, sum2 = 0;

        for (int &x : a) {
            cin >> x;
            sum1 += x;
            xorSum ^= x;
        }

        if (xorSum == 0) {
            cout << -1 << '\n';
            continue;
        }

        for (int x : a)
            sum2 += x ^ xorSum;

        if (sum1 == sum2)
            cout << xorSum << '\n';
        else
            cout << -1 << '\n';
    }

    return 0;
}