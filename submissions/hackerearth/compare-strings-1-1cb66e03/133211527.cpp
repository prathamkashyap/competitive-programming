#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    string a, b;
    cin >> a >> b;

    int pWin = n;  // Leftmost index where B[j] == '1' and A[j] == '0'
    int pLose = n; // Leftmost index where A[j] == '1' and B[j] == '0'

    for (int j = 0; j < n; ++j) {
        if (pWin == n && b[j] == '1' && a[j] == '0') {
            pWin = j;
        }
        if (pLose == n && a[j] == '1' && b[j] == '0') {
            pLose = j;
        }
    }

    while (q--) {
        int i;
        cin >> i;
        int idx = i - 1; // Convert 1-based index to 0-based

        if (b[idx] == '0') {
            b[idx] = '1';
            if (a[idx] == '0') {
                pWin = min(pWin, idx);
            } else if (idx == pLose) {
                while (pLose < n && !(a[pLose] == '1' && b[pLose] == '0')) {
                    ++pLose;
                }
            }
        }

        cout << (pWin <= pLose ? "YES\n" : "NO\n");
    }

    return 0;
}
