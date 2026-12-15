#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // prefXor[i] = XOR sum of a[0 ... i-1]
    // oneCount[i] = number of 1s in prefXor[0 ... i]
    vector<int> prefXor(n + 1, 0);
    vector<int> oneCount(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        prefXor[i] = prefXor[i - 1] ^ a[i - 1];
        oneCount[i] = oneCount[i - 1] + prefXor[i];
    }

    while (q--) {
        int x, y;
        long long k;
        cin >> x >> y >> k;

        long long m = y - x + 1; // Subarray length
        long long totalPrefixes = m + 1;

        if (k >= 1) {
            long long half1 = totalPrefixes / 2;
            long long half2 = totalPrefixes - half1;
            cout << half1 * half2 << '\n';
        } else {
            // Count 1s in prefXor[x ... y + 1]
            long long c1 = oneCount[y + 1] - (x > 0 ? oneCount[x - 1] : 0);
            long long c0 = totalPrefixes - c1;
            cout << c0 * c1 << '\n';
        }
    }

    return 0;
}
