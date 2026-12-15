#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

using i64 = long long;
using i128 = __int128_t;

struct Stats {
    i128 cnt = 0;
    i128 sx = 0;
    i128 sy = 0;
    i128 sx2 = 0;
    i128 sy2 = 0;

    void add_point(i64 x, i64 y) {
        cnt += 1;
        sx += x;
        sy += y;
        sx2 += static_cast<i128>(x) * x;
        sy2 += static_cast<i128>(y) * y;
    }

    Stats& operator+=(const Stats& o) {
        cnt += o.cnt;
        sx += o.sx;
        sy += o.sy;
        sx2 += o.sx2;
        sy2 += o.sy2;
        return *this;
    }

    Stats& operator-=(const Stats& o) {
        cnt -= o.cnt;
        sx -= o.sx;
        sy -= o.sy;
        sx2 -= o.sx2;
        sy2 -= o.sy2;
        return *this;
    }
};

struct Fenwick {
    int n;
    vector<Stats> bit;

    explicit Fenwick(int n) : n(n), bit(n + 1) {}

    void update(int idx, i64 x, i64 y) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx].add_point(x, y);
        }
    }

    Stats query(int idx) const {
        Stats res;
        for (; idx > 0; idx -= idx & -idx) {
            res += bit[idx];
        }
        return res;
    }
};

struct SubQuery {
    int q_idx;
    int y;
    int sign;
};

struct Point {
    int x, y;
};

static void print_i128(i128 val) {
    if (val < 0) {
        cout << '-';
        val = -val;
    }
    if (val == 0) {
        cout << '0';
        return;
    }
    string s;
    while (val > 0) {
        s.push_back(static_cast<char>('0' + static_cast<int>(val % 10)));
        val /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p, q;
    if (!(cin >> p >> q)) {
        return 0;
    }

    const int MAXC = 20000;
    vector<vector<Point>> pts_at_x(MAXC + 1);

    for (int i = 0; i < p; ++i) {
        int x, y;
        cin >> x >> y;
        if (1 <= x && x <= MAXC && 1 <= y && y <= MAXC) {
            pts_at_x[x].push_back({x, y});
        }
    }

    vector<vector<SubQuery>> sq_at_x(MAXC + 1);
    for (int i = 0; i < q; ++i) {
        int x1, x2, y1, y2;
        cin >> x1 >> x2 >> y1 >> y2;
        x1 = max(1, x1);
        x2 = min(MAXC, x2);
        y1 = max(1, y1);
        y2 = min(MAXC, y2);

        if (x1 > x2 || y1 > y2) {
            continue;
        }

        sq_at_x[x2].push_back({i, y2, +1});
        if (x1 > 1) {
            sq_at_x[x1 - 1].push_back({i, y2, -1});
        }
        if (y1 > 1) {
            sq_at_x[x2].push_back({i, y1 - 1, -1});
            if (x1 > 1) {
                sq_at_x[x1 - 1].push_back({i, y1 - 1, +1});
            }
        }
    }

    vector<Stats> ans_stats(q);
    Fenwick bit(MAXC);

    for (int x = 1; x <= MAXC; ++x) {
        for (const auto& pt : pts_at_x[x]) {
            bit.update(pt.y, pt.x, pt.y);
        }
        for (const auto& sq : sq_at_x[x]) {
            Stats cur = bit.query(sq.y);
            if (sq.sign > 0) {
                ans_stats[sq.q_idx] += cur;
            } else {
                ans_stats[sq.q_idx] -= cur;
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        const Stats& st = ans_stats[i];
        i128 n = st.cnt;
        i128 nx0 = (n > 0) ? st.sx : 0;
        i128 ny0 = (n > 0) ? st.sy : 0;
        i128 n2r2 = (n > 0) ? (n * (st.sx2 + st.sy2) - st.sx * st.sx - st.sy * st.sy) : 0;
        i128 nd2 = (n >= 2) ? (2 * n2r2) : 0;

        print_i128(nx0 + ny0 + n2r2 + nd2);
        cout << '\n';
    }

    return 0;
}
