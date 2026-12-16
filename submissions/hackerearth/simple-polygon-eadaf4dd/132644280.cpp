#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

struct Segment {
    ll x1, y1, x2, y2;
    int polygon;
    int sign;
};

vector<Segment> segments;
ll sweepX, queryY;
int sweepMode;

struct Compare {
    bool operator()(int a, int b) const {
        if (a == b) return false;

        auto getValue = [&](int id) -> pair<i128, ll> {
            if (id == -1) {
                return {(i128)queryY, 1};
            }

            const auto& s = segments[id];

            ll dx = s.x2 - s.x1;

            i128 num = (i128)s.y1 * dx +
                       (i128)(s.y2 - s.y1) * (sweepX - s.x1);

            return {num, dx};
        };

        auto [na, da] = getValue(a);
        auto [nb, db] = getValue(b);

        i128 diff = na * db - nb * da;

        if (diff != 0) {
            return diff < 0;
        }

        auto slope = [&](int id) -> pair<ll, ll> {
            if (id == -1) return {0, 1};

            const auto& s = segments[id];

            return {s.y2 - s.y1, s.x2 - s.x1};
        };

        auto [sa, xa] = slope(a);
        auto [sb, xb] = slope(b);

        i128 slopeDiff = (i128)sa * xb - (i128)sb * xa;

        if (slopeDiff != 0) {
            return sweepMode == 1
                       ? slopeDiff < 0
                       : slopeDiff > 0;
        }

        return a < b;
    }
};

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
        }
    }

    int sum(int idx) const {
        int res = 0;

        for (; idx > 0; idx -= idx & -idx) {
            res += bit[idx];
        }

        return res;
    }

    int rangeSum(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};

struct Operation {
    int type;
    int a;
    int b;
};

struct Vertical {
    ll x, low, high;
    int polygon;

    bool operator<(const Vertical& other) const {
        if (x != other.x) return x < other.x;
        return low < other.low;
    }
};

ll pointKey(ll x, ll y) {
    return x * 100000001LL + y;
}

void solve() {
    int n;
    cin >> n;

    segments.clear();

    vector<int> minX(n + 1, INT_MAX);
    vector<ll> minY(n + 1, 0);

    vector<pair<int, int>> starts, ends;
    vector<Vertical> verticals;

    unordered_map<ll, int> vertexOwner;
    vertexOwner.max_load_factor(0.7);

    for (int p = 1; p <= n; p++) {
        int k;
        cin >> k;

        vector<pair<ll, ll>> points(k);

        for (int i = 0; i < k; i++) {
            cin >> points[i].first >> points[i].second;

            ll x = points[i].first;
            ll y = points[i].second;

            vertexOwner[pointKey(x, y)] = p;

            if (x < minX[p]) {
                minX[p] = x;
                minY[p] = y;
            }
        }

        i128 area = 0;

        for (int i = 0; i < k; i++) {
            auto [x1, y1] = points[i];
            auto [x2, y2] = points[(i + 1) % k];

            area += (i128)x1 * y2 - (i128)x2 * y1;
        }

        int orientation = area > 0 ? 1 : -1;

        for (int i = 0; i < k; i++) {
            auto [x1, y1] = points[i];
            auto [x2, y2] = points[(i + 1) % k];

            if (x1 == x2) {
                verticals.push_back({
                    x1,
                    min(y1, y2),
                    max(y1, y2),
                    p
                });

                continue;
            }

            int sign = orientation * (x2 > x1 ? 1 : -1);

            if (x1 > x2) {
                swap(x1, x2);
                swap(y1, y2);
            }

            int id = segments.size();

            segments.push_back({
                x1, y1, x2, y2, p, sign
            });

            starts.push_back({(int)x1, id});
            ends.push_back({(int)x2, id});
        }
    }

    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());
    sort(verticals.begin(), verticals.end());

    vector<pair<int, int>> polygonStarts;

    for (int p = 1; p <= n; p++) {
        polygonStarts.push_back({minX[p], p});
    }

    sort(polygonStarts.begin(), polygonStarts.end());

    int q;
    cin >> q;

    vector<Operation> operations;
    vector<pair<ll, int>> pointEvents;
    vector<ll> pointX, pointY;

    operations.reserve(q);

    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;

        if (type == 1) {
            int x, y;
            cin >> x >> y;

            int id = pointX.size();

            pointX.push_back(x);
            pointY.push_back(y);

            operations.push_back({1, id, 0});
            pointEvents.push_back({x, id});
        } else {
            int u;
            cin >> u;

            operations.push_back({2, u, 0});
        }
    }

    sort(pointEvents.begin(), pointEvents.end());

    vector<int> parent(n + 1, 0);
    vector<int> owner(pointX.size(), 0);

    set<int, Compare> active;

    vector<set<int, Compare>::iterator> iterators(segments.size());

    auto comparePoint = [&](int id, ll y) -> int {
        const auto& s = segments[id];

        ll dx = s.x2 - s.x1;

        i128 segmentY =
            (i128)s.y1 * dx +
            (i128)(s.y2 - s.y1) * (sweepX - s.x1);

        i128 pointYValue = (i128)y * dx;

        if (segmentY < pointYValue) return -1;
        if (segmentY > pointYValue) return 1;

        return 0;
    };

    auto locate = [&](ll y, bool boundary) -> int {
        if (active.empty()) return 0;

        queryY = y;

        auto it = active.lower_bound(-1);

        if (boundary) {
            if (it != active.end() && comparePoint(*it, y) == 0) {
                return segments[*it].polygon;
            }

            if (it != active.begin()) {
                auto prevIt = prev(it);

                if (comparePoint(*prevIt, y) == 0) {
                    return segments[*prevIt].polygon;
                }
            }
        }

        if (it == active.begin()) return 0;

        --it;

        const auto& s = segments[*it];

        if (s.sign == 1) {
            return s.polygon;
        }

        return parent[s.polygon];
    };

    int si = 0, ei = 0, pi = 0, qi = 0;

    const ll INF = (1LL << 60);

    while (si < (int)starts.size() ||
           ei < (int)ends.size() ||
           pi < (int)polygonStarts.size() ||
           qi < (int)pointEvents.size()) {

        ll x = INF;

        if (si < (int)starts.size())
            x = min(x, (ll)starts[si].first);

        if (ei < (int)ends.size())
            x = min(x, (ll)ends[ei].first);

        if (pi < (int)polygonStarts.size())
            x = min(x, (ll)polygonStarts[pi].first);

        if (qi < (int)pointEvents.size())
            x = min(x, pointEvents[qi].first);

        sweepX = x;
        sweepMode = -1;

        while (ei < (int)ends.size() &&
               ends[ei].first == x) {

            int id = ends[ei].second;

            active.erase(iterators[id]);
            ei++;
        }

        sweepMode = 1;

        while (pi < (int)polygonStarts.size() &&
               polygonStarts[pi].first == x) {

            int p = polygonStarts[pi].second;

            parent[p] = locate(minY[p], false);

            pi++;
        }

        while (si < (int)starts.size() &&
               starts[si].first == x) {

            int id = starts[si].second;

            iterators[id] = active.insert(id).first;

            si++;
        }

        while (qi < (int)pointEvents.size() &&
               pointEvents[qi].first == x) {

            int id = pointEvents[qi].second;

            ll px = pointX[id];
            ll py = pointY[id];

            auto vertexIt = vertexOwner.find(pointKey(px, py));

            if (vertexIt != vertexOwner.end()) {
                owner[id] = vertexIt->second;
            } else {
                Vertical key{px, py, LLONG_MAX, INT_MAX};

                auto it = upper_bound(
                    verticals.begin(),
                    verticals.end(),
                    key
                );

                bool found = false;

                if (it != verticals.begin()) {
                    --it;

                    if (it->x == px &&
                        it->low <= py &&
                        py <= it->high) {

                        owner[id] = it->polygon;
                        found = true;
                    }
                }

                if (!found) {
                    owner[id] = locate(py, true);
                }
            }

            qi++;
        }
    }

    vector<vector<int>> children(n + 1);

    for (int i = 1; i <= n; i++) {
        children[parent[i]].push_back(i);
    }

    vector<int> tin(n + 1), tout(n + 1);
    vector<int> order;

    order.reserve(n + 1);
    order.push_back(0);

    int timer = 0;

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        tin[u] = ++timer;

        for (int v : children[u]) {
            order.push_back(v);
        }
    }

    vector<vector<int>> tree(n + 1);

    for (int i = 1; i <= n; i++) {
        tree[parent[i]].push_back(i);
    }

    vector<pair<int, int>> stack;
    stack.push_back({0, 0});

    timer = 0;

    while (!stack.empty()) {
        auto [u, state] = stack.back();
        stack.pop_back();

        if (state == 0) {
            tin[u] = ++timer;

            stack.push_back({u, 1});

            for (int i = (int)tree[u].size() - 1; i >= 0; i--) {
                stack.push_back({tree[u][i], 0});
            }
        } else {
            tout[u] = timer;
        }
    }

    Fenwick fw(n + 1);

    for (const auto& op : operations) {
        if (op.type == 1) {
            int p = owner[op.a];

            fw.add(tin[p], 1);
        } else {
            int u = op.a;

            cout << fw.rangeSum(tin[u], tout[u]) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}