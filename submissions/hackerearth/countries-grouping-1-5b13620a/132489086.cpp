#include <iostream>
#include <vector>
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

        int i = 0, cnt = 0;
        bool ok = true;

        while (i < n) {
            int k = a[i];

            if (i + k > n) {
                ok = false;
                break;
            }

            for (int j = i; j < i + k; ++j) {
                if (a[j] != k) {
                    ok = false;
                    break;
                }
            }

            if (!ok)
                break;

            ++cnt;
            i += k;
        }

        if (ok)
            cout << cnt << '\n';
        else
            cout << "Invalid Data\n";
    }

    return 0;
}