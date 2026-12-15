#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;

        long long even_cnt = 0;
        long long odd_cnt = 0;

        for (int i = 0; i < n; ++i) {
            long long x;
            cin >> x;
            if (x % 2 == 0) {
                ++even_cnt;
            } else {
                ++odd_cnt;
            }
        }

        long long even_pairs = even_cnt * (even_cnt - 1) / 2;
        long long odd_pairs = odd_cnt * (odd_cnt - 1) / 2;

        cout << (even_pairs + odd_pairs) << '\n';
    }

    return 0;
}