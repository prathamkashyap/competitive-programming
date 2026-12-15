#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

struct Phone {
    long long price;
    long long rating;
};

int osId(const string &s) {
    if (s == "windows")
        return 0;
    if (s == "android")
        return 1;
    return 2;
}

int ramId(int x) {
    if (x == 2)
        return 0;
    if (x == 4)
        return 1;
    return 2;
}

int memId(int x) {
    return x == 32 ? 0 : 1;
}

int id(int os, int ram, int mem) {
    return os * 6 + ram * 2 + mem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<Phone>> v(18);

    for (int i = 0; i < n; ++i) {
        string s;
        int a, b;
        long long c, d;

        cin >> s >> a >> b >> c >> d;

        int idx = id(osId(s), ramId(a), memId(b));
        v[idx].push_back({c, d});
    }

    for (auto &x : v) {
        sort(x.begin(), x.end(), [](const Phone &a, const Phone &b) {
            return a.price < b.price;
        });

        long long mx = 0;

        for (auto &p : x) {
            mx = max(mx, p.rating);
            p.rating = mx;
        }
    }

    int q;
    cin >> q;

    while (q--) {
        string s;
        int a, b;
        long long budget;

        cin >> s >> a >> b >> budget;

        int idx = id(osId(s), ramId(a), memId(b));
        auto &x = v[idx];

        int l = 0, r = (int)x.size() - 1;
        int pos = -1;

        while (l <= r) {
            int mid = l + (r - l) / 2;

            if (x[mid].price <= budget) {
                pos = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        if (pos == -1)
            cout << -1 << '\n';
        else
            cout << x[pos].rating << '\n';
    }

    return 0;
}