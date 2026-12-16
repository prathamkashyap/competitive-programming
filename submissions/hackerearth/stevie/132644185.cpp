#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), b(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    unordered_map<int, int> maxValue;

    for (int i = 0; i < n; i++) {
        maxValue[a[i]] = max(maxValue[a[i]], b[i]);
    }

    for (int i = 0; i < n; i++) {
        cout << maxValue[a[i]] << (i == n - 1 ? '\n' : ' ');
    }

    return 0;
}