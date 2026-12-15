#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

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

        sort(a.begin(), a.end());

        int cnt = 1;

        for (int i = 1; i < n; ++i) {
            if (a[i] != a[i - 1])
                ++cnt;
        }

        cout << (cnt % 2 ? 'P' : 'Q') << '\n';
    }

    return 0;
}