#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

const int MAXN = 10000;
const int MAXV = 1000;

int bit[MAXN + 1][MAXV + 1];
int n;

void update(int idx, int value, int delta) {
    for (int i = idx; i <= n; i += i & -i) {
        for (int j = value; j <= MAXV; j += j & -j) {
            bit[i][j] += delta;
        }
    }
}

int prefixSum(int idx, int value) {
    int result = 0;

    for (int i = idx; i > 0; i -= i & -i) {
        for (int j = value; j > 0; j -= j & -j) {
            result += bit[i][j];
        }
    }

    return result;
}

int rangeCount(int l, int r, int value) {
    return prefixSum(r, value) - prefixSum(l - 1, value);
}

int kthSmallest(int l, int r, int k) {
    int low = 1;
    int high = MAXV;

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (rangeCount(l, r, mid) >= k) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    return low;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        cin >> n;

        memset(bit, 0, sizeof(bit));

        vector<int> a(n + 1);

        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            update(i, a[i], 1);
        }

        int q;
        cin >> q;

        while (q--) {
            int type;
            cin >> type;

            if (type == 1) {
                int x, k;
                cin >> x >> k;

                update(x, a[x], -1);
                a[x] = k;
                update(x, a[x], 1);
            } else {
                int x, y, k;
                cin >> x >> y >> k;

                cout << kthSmallest(x, y, k) << '\n';
            }
        }
    }

    return 0;
}
