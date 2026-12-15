#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> H(n, vector<int>(n));
    vector<vector<int>> V(n, vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> V[i][j];
        }
    }

    vector<ll> dp(n + 1, 0);
    vector<ll> suffixMax(n + 2, 0);

    for (int i = 0; i < n; i++) {
        suffixMax[n] = dp[n];

        for (int j = n - 1; j >= 0; j--) {
            suffixMax[j] = max(dp[j], suffixMax[j + 1]);
        }

        vector<ll> prefixV(n + 1, 0);
        vector<ll> suffixH(n + 1, 0);

        for (int j = 0; j < n; j++) {
            prefixV[j + 1] = prefixV[j] + V[i][j];
        }

        for (int j = n - 1; j >= 0; j--) {
            suffixH[j] = suffixH[j + 1] + H[i][j];
        }

        for (int j = 0; j <= n; j++) {
            dp[j] = suffixMax[j] + prefixV[j] + suffixH[j];
        }
    }

    cout << *max_element(dp.begin(), dp.end()) << '\n';

    return 0;
}