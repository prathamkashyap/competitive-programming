#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;

        long long even_seen = 0;
        long long odd_seen = 0;
        long long ans = 0;
        unordered_map<long long, long long> freq;

        for (int i = 0; i < n; ++i) {
            long long x;
            cin >> x;

            long long same_parity_before = (x % 2 == 0) ? even_seen : odd_seen;
            long long same_value_before = freq[x];

            ans += max(0LL, same_parity_before - same_value_before);

            freq[x] += 1;
            if (x % 2 == 0) {
                ++even_seen;
            } else {
                ++odd_seen;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}