#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    unordered_map<int, ll> cnt;
    cnt[0] = 1;

    int pref = 0;
    ll ans = 0;

    for (int x : a) {
        if (x % 2)
            ++pref;
        else
            --pref;

        ans += cnt[pref];
        ++cnt[pref];
    }

    cout << ans << '\n';

    return 0;
}