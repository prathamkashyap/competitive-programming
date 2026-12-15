#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    string s;
    if (!(cin >> n >> k >> s)) return 0;

    vector<int> cur(n), nxt(n);
    for (int i = 0; i < n; ++i) {
        cur[i] = s[i] - 'A';
    }

    for (int bit = 62; bit >= 0; --bit) {
        long long step_ll = (1LL << bit);
        if ((k & step_ll) != 0) {
            int step = static_cast<int>(step_ll % n);
            for (int i = 0; i < n; ++i) {
                int j = i + step;
                if (j >= n) j -= n;
                nxt[i] = cur[i] ^ cur[j];
            }
            cur.swap(nxt);
        }
    }

    for (int i = 0; i < n; ++i) {
        s[i] = static_cast<char>('A' + cur[i]);
    }

    cout << s << '\n';
    return 0;
}
