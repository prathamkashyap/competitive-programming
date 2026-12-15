#include <iostream>
#include <string>

using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    string r;
    cin >> r;

    long long g = 0, c = 0;

    for (char ch : r) {
        if (ch == 'G')
            ++g;
        else if (ch == 'C')
            ++c;
    }

    long long mx = -1;
    int ans = 1;

    for (int i = 1; i <= n; ++i) {
        int l;
        string s;

        cin >> l >> s;

        long long gs = 0, cs = 0;

        for (char ch : s) {
            if (ch == 'G')
                ++gs;
            else if (ch == 'C')
                ++cs;
        }

        long long cur = g * cs + gs * c;

        if (cur > mx) {
            mx = cur;
            ans = i;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}