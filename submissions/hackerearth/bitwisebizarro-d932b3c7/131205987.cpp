#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<long long> a(N);
        for (long long &x : a)
            cin >> x;

        vector<pair<long long, long long>> prev, cur;
        long long ans = 0;

        for (long long x : a) {
            cur.clear();

            cur.push_back({x, 1});

            for (auto &[value, cnt] : prev) {
                long long newOr = value | x;

                if (cur.back().first == newOr) {
                    cur.back().second += cnt;
                } else {
                    cur.push_back({newOr, cnt});
                }
            }

            prev.swap(cur);

            for (auto &[value, cnt] : prev) {
                if (__builtin_popcountll(value) & 1)
                    ans += cnt;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}