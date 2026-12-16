#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

ull splitmix64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct Hash {
    ull a = 0, b = 0;

    Hash operator^(const Hash& other) const {
        return {a ^ other.a, b ^ other.b};
    }

    Hash& operator^=(const Hash& other) {
        a ^= other.a;
        b ^= other.b;
        return *this;
    }

    bool operator==(const Hash& other) const {
        return a == other.a && b == other.b;
    }
};

Hash getHash(long long x) {
    return {
        splitmix64(x + 0x123456789abcdefULL),
        splitmix64(x + 0xfedcba987654321ULL)
    };
}

class Fenwick {
    int n;
    vector<Hash> bit;

public:
    Fenwick(int n) : n(n), bit(n + 1) {}

    void update(int i, Hash val) {
        for (; i <= n; i += i & -i) {
            bit[i] ^= val;
        }
    }

    Hash query(int i) {
        Hash res;

        for (; i > 0; i -= i & -i) {
            res ^= bit[i];
        }

        return res;
    }

    void rangeUpdate(int l, int r, Hash val) {
        update(l, val);

        if (r + 1 <= n) {
            update(r + 1, val);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, q;
        cin >> n >> q;

        Fenwick fw(n);

        while (q--) {
            int type;
            cin >> type;

            if (type == 1) {
                int x, y;
                long long l, r;
                cin >> x >> y >> l >> r;

                Hash val = getHash(l) ^ getHash(r + 1);
                fw.rangeUpdate(x, y, val);
            } else {
                int x, y;
                cin >> x >> y;

                cout << (fw.query(x) == fw.query(y) ? "YES" : "NO") << '\n';
            }
        }
    }

    return 0;
}