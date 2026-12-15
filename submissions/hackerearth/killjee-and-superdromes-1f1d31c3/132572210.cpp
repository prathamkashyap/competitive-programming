#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(int n, int base) {
    vector<int> digits;

    while (n > 0) {
        digits.push_back(n % base);
        n /= base;
    }

    int l = 0, r = digits.size() - 1;

    while (l < r) {
        if (digits[l] != digits[r]) {
            return false;
        }
        l++;
        r--;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 1000000;
    vector<int> prefix(MAXN + 1, 0);

    for (int i = 1; i <= MAXN; i++) {
        prefix[i] = prefix[i - 1];

        if (isPalindrome(i, 10) && isPalindrome(i, 2)) {
            prefix[i]++;
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int n;
        cin >> n;
        cout << prefix[n] << '\n';
    }

    return 0;
}