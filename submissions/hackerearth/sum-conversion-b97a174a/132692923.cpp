#include <bits/stdc++.h>
using namespace std;

const int OFFSET = 15000;
const int MAX_SIZE = 30001;

void solve() {
    int n, k;
    cin >> n >> k;

    bitset<MAX_SIZE> dp;
    dp[OFFSET] = 1;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        bitset<MAX_SIZE> next = dp;

        next |= dp << i;
        next |= dp >> i;
        next |= dp >> (2 * x);

        dp = next;
    }

    int originalSum = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        cin >> n >> k;

        bitset<MAX_SIZE> dp;
        dp[OFFSET] = 1;

        int sum = 0;

        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;

            sum += x;

            bitset<MAX_SIZE> next = dp;

            next |= dp << i;
            next |= dp >> i;
            next |= dp >> (2 * x);

            dp = next;
        }

        int target = OFFSET + k - sum;

        if (target >= 0 && target < MAX_SIZE && dp[target]) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}