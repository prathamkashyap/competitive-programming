#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Town {
    long long pos;
    long long pop;
};

long maximumPeople(vector<long> p, vector<long> x, vector<long> y, vector<long> r) {
    int n = static_cast<int>(p.size());
    int m = static_cast<int>(y.size());

    vector<Town> towns(n);
    vector<long long> pos(n);
    for (int i = 0; i < n; ++i) {
        towns[i] = {static_cast<long long>(x[i]), static_cast<long long>(p[i])};
    }

    sort(towns.begin(), towns.end(), [](const Town& a, const Town& b) {
        return a.pos < b.pos;
    });
    for (int i = 0; i < n; ++i) {
        pos[i] = towns[i].pos;
    }

    struct CloudRange {
        int l;
        int r;
    };
    vector<CloudRange> ranges(m, {1, 0});
    vector<int> cover_diff(n + 1, 0);

    for (int j = 0; j < m; ++j) {
        long long left_bound = static_cast<long long>(y[j]) - static_cast<long long>(r[j]);
        long long right_bound = static_cast<long long>(y[j]) + static_cast<long long>(r[j]);

        int idxL = static_cast<int>(lower_bound(pos.begin(), pos.end(), left_bound) - pos.begin());
        int idxR = static_cast<int>(upper_bound(pos.begin(), pos.end(), right_bound) - pos.begin()) - 1;

        if (idxL <= idxR) {
            ranges[j] = {idxL, idxR};
            cover_diff[idxL] += 1;
            cover_diff[idxR + 1] -= 1;
        }
    }

    long long base_sunny = 0;
    vector<long long> solo_pref(n, 0);
    int cur_cover = 0;

    for (int i = 0; i < n; ++i) {
        cur_cover += cover_diff[i];
        long long prev_solo = (i > 0) ? solo_pref[i - 1] : 0;

        if (cur_cover == 0) {
            base_sunny += towns[i].pop;
            solo_pref[i] = prev_solo;
        } else if (cur_cover == 1) {
            solo_pref[i] = prev_solo + towns[i].pop;
        } else {
            solo_pref[i] = prev_solo;
        }
    }

    long long best_freed = 0;
    for (int j = 0; j < m; ++j) {
        int l = ranges[j].l;
        int r = ranges[j].r;
        if (l <= r) {
            long long freed = solo_pref[r] - (l > 0 ? solo_pref[l - 1] : 0);
            if (freed > best_freed) {
                best_freed = freed;
            }
        }
    }

    return static_cast<long>(base_sunny + best_freed);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long> p(n), x(n);
    for (int i = 0; i < n; ++i) cin >> p[i];
    for (int i = 0; i < n; ++i) cin >> x[i];

    int m;
    cin >> m;
    vector<long> y(m), r(m);
    for (int i = 0; i < m; ++i) cin >> y[i];
    for (int i = 0; i < m; ++i) cin >> r[i];

    cout << maximumPeople(p, x, y, r) << '\n';
    return 0;
}
