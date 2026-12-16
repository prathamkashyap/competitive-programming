#include <bits/stdc++.h>
using namespace std;

vector<int> solve(int n, vector<int> a) {
    sort(a.begin(), a.end(), [](int x, int y) {
        bool px = __builtin_popcount(x) & 1;
        bool py = __builtin_popcount(y) & 1;

        if (px != py)
            return px < py;   // even parity first

        return x < y;         // ascending within same parity
    });

    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int &x : a)
            cin >> x;

        vector<int> ans = solve(n, a);

        for (int x : ans)
            cout << x << ' ';
        cout << '\n';
    }

    return 0;
}