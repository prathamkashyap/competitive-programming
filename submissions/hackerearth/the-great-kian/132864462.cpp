#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long sum[3] = {0, 0, 0};

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        sum[i % 3] += x;
    }

    cout << sum[0] << " " << sum[1] << " " << sum[2] << '\n';

    return 0;
}