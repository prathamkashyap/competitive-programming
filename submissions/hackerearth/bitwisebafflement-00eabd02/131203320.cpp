#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

struct State {
    long long even = 0;
    long long odd = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<long long> A(N);
        for (long long &x : A)
            cin >> x;

        vector<pair<long long, State>> prev, cur;
        long long ans = 0;

        for (long long x : A) {
            cur.clear();

            int p = __builtin_popcountll(x) & 1;

            cur.push_back({x, {p == 0, p == 1}});

            for (auto &[v, s] : prev) {
                long long nv = v & x;

                if (cur.back().first == nv) {
                    if (p == 0) {
                        cur.back().second.even += s.even;
                        cur.back().second.odd += s.odd;
                    } else {
                        cur.back().second.even += s.odd;
                        cur.back().second.odd += s.even;
                    }
                } else {
                    State ns;

                    if (p == 0) {
                        ns.even = s.even;
                        ns.odd = s.odd;
                    } else {
                        ns.even = s.odd;
                        ns.odd = s.even;
                    }

                    cur.push_back({nv, ns});
                }
            }

            prev.swap(cur);

            for (auto &[v, s] : prev) {
                if (__builtin_popcountll(v) & 1)
                    ans += s.even;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}