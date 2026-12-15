#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> priority(n + 1, 0);

    while (q--) {
        int x;
        cin >> x;

        bool assigned = false;

        for (int i = min(x, n); i >= 1; i--) {
            if (priority[i] < x) {
                priority[i] = x;
                assigned = true;
                break;
            }
        }

        cout << (assigned ? "YES" : "NO") << '\n';
    }

    return 0;
}