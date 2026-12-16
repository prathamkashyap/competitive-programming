#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int b, k;
    cin >> b >> k;

    long long ans = -1;

    for (int mask = 0; mask < (1 << 9); mask++) {
        vector<int> digits;
        int sum = 0;

        for (int d = 1; d <= 9; d++) {
            if (mask & (1 << (d - 1))) {
                digits.push_back(d);
                sum += d;
            }
        }

        if ((int)digits.size() != k)
            continue;

        int beauty = sum % 9;
        if (beauty == 0)
            beauty = 9;

        if (beauty != b)
            continue;

        long long num = 0;
        for (int d : digits)
            num = num * 10 + d;

        if (ans == -1 || num < ans)
            ans = num;
    }

    cout << ans << '\n';

    return 0;
}