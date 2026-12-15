#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll solve(int n, vector<int> a) {
    unordered_map<int, ll> freq;

    for (int x : a)
        freq[x]++;

    ll mx = 0;

    for (auto p : freq)
        mx = max(mx, p.second);

    ll ans = 0;

    for (auto p : freq) {
        if (p.second == mx)
            ans++;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    cout << solve(n, a);

    return 0;
}