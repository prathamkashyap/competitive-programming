#include <iostream>
#include <string>
#include <vector>
 
using namespace std;
 
using ll = long long;
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    string s;
    cin >> s;
 
    ll C, P;
    cin >> C >> P;
 
    int n = s.size();
 
    vector<ll> left(n + 1, 0), right(n + 1, 0);
 
    for (int i = 0; i < n; ++i) {
        ll val = 0;
 
        for (int len = 1; len <= 25 && i + len <= n; ++len) {
            val = val * 2 + (s[i + len - 1] - '0');
 
            if (val == C)
                ++left[i + len];
 
            if (val == P)
                ++right[i];
        }
    }
 
    ll ans = 0;
 
    for (int i = 0; i <= n; ++i)
        ans += left[i] * right[i];
 
    cout << ans << '\n';
 
    return 0;
}