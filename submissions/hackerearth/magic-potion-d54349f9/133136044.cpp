#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    cin >> n >> k;

    vector<long long> a(n);

    for (int i = 0; i < n; i++)
        cin >> a[i];

    unordered_map<long long, long long> mp;
    mp[0] = 1;

    long long sum = 0, cnt = 0;

    for (int i = 0; i < n; i++) {
        sum += a[i];

        if (mp.count(sum - k))
            cnt += mp[sum - k];

        mp[sum]++;
    }

    long long l = 0, s = 0, maxLen = 0;

    for (int r = 0; r < n; r++) {
        s += a[r];

        while (s > k && l <= r) {
            s -= a[l];
            l++;
        }

        if (s == k)
            maxLen = max(maxLen, r - l + 1);
    }

    cout << cnt << " " << n - maxLen << '\n';

    return 0;
}