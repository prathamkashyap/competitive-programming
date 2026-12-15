#include <iostream>
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

using ull = uint64_t;

struct Hash3 {
    ull x, y, z;

    bool operator==(const Hash3& other) const noexcept {
        return x == other.x && y == other.y && z == other.z;
    }
};

struct Hash3Hasher {
    static ull mix(ull x) noexcept {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(const Hash3& h) const noexcept {
        ull a = mix(h.x);
        ull b = mix(h.y);
        ull c = mix(h.z);

        return static_cast<size_t>(
            a ^ (b + 0x9e3779b97f4a7c15ULL + (a << 6) + (a >> 2))
              ^ (c + 0x517cc1b727220a95ULL)
        );
    }
};

class GridHasher {
    int n;
    string rows[2];
    vector<Hash3> pw;
    vector<Hash3> pref[2], revPref[2];

    static Hash3 add(const Hash3& a, const Hash3& b) {
        return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    static Hash3 sub(const Hash3& a, const Hash3& b) {
        return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    static Hash3 mul(const Hash3& a, const Hash3& b) {
        return {a.x * b.x, a.y * b.y, a.z * b.z};
    }

public:
    GridHasher(const string& a, const string& b)
        : n(static_cast<int>(a.size())) {
        rows[0] = a;
        rows[1] = b;

        pw.resize(n + 1);
        pw[0] = {1, 1, 1};

        for (int i = 1; i <= n; ++i) {
            pw[i] = {
                pw[i - 1].x * 26ULL,
                pw[i - 1].y * 37ULL,
                pw[i - 1].z * 73ULL
            };
        }

        for (int r = 0; r < 2; ++r) {
            pref[r].assign(n + 1, {0, 0, 0});
            revPref[r].assign(n + 1, {0, 0, 0});

            string rev(rows[r].rbegin(), rows[r].rend());

            for (int i = 0; i < n; ++i) {
                ull c1 = static_cast<unsigned char>(rows[r][i])
                       - static_cast<unsigned char>('a');

                ull c2 = static_cast<unsigned char>(rev[i])
                       - static_cast<unsigned char>('a');

                pref[r][i + 1] = {
                    pref[r][i].x * 26ULL + c1,
                    pref[r][i].y * 37ULL + c1,
                    pref[r][i].z * 73ULL + c1
                };

                revPref[r][i + 1] = {
                    revPref[r][i].x * 26ULL + c2,
                    revPref[r][i].y * 37ULL + c2,
                    revPref[r][i].z * 73ULL + c2
                };
            }
        }
    }

    // Hash of rows[row][l..r).
    Hash3 forward(int row, int l, int r) const {
        return sub(
            pref[row][r],
            mul(pref[row][l], pw[r - l])
        );
    }

    // Hash of the substring rows[row][l..r) in reverse.
    Hash3 reversed(int row, int l, int r) const {
        return sub(
            revPref[row][n - l],
            mul(revPref[row][n - r], pw[r - l])
        );
    }

    // Concatenate two string hashes.
    Hash3 concat(const Hash3& a, const Hash3& b,
                 int lenB) const {
        return add(mul(a, pw[lenB]), b);
    }

    Hash3 appendChar(const Hash3& h, char c) const {
        ull v = static_cast<unsigned char>(c)
              - static_cast<unsigned char>('a');

        return {
            h.x * 26ULL + v,
            h.y * 37ULL + v,
            h.z * 73ULL + v
        };
    }

    const string& row(int i) const {
        return rows[i];
    }
};

static void addFamily(
    const string& s0,
    const string& s1,
    unordered_set<Hash3, Hash3Hasher>& seen
) {
    int n = static_cast<int>(s0.size());
    GridHasher h(s0, s1);

    for (int i = 0; i < n; ++i) {
        // Reverse the first-row prefix, then append
        // the second-row prefix.
        Hash3 cur = h.concat(
            h.reversed(0, 0, i + 1),
            h.forward(1, 0, i + 1),
            i + 1
        );

        int w = 1;
        int j = i;

        while (true) {
            int len = n - j - 1;

            // Complete the path with the remaining suffixes.
            Hash3 candidate = h.concat(
                cur, h.forward(w, j + 1, n), len
            );

            candidate = h.concat(
                candidate,
                h.reversed(1 - w, j + 1, n),
                len
            );

            seen.insert(candidate);

            ++j;
            if (j >= n - 1) {
                break;
            }

            // Extend the traversed prefix to the next column.
            cur = h.appendChar(cur, h.row(w)[j]);
            cur = h.appendChar(cur, h.row(1 - w)[j]);

            w ^= 1;
        }
    }
}

int gridlandProvinces(string s1, string s2) {
    int n = static_cast<int>(s1.size());

    unordered_set<Hash3, Hash3Hasher> seen;

    size_t maxCandidates =
        4ULL * (static_cast<size_t>(n) * (n - 1) / 2 + 1);

    seen.reserve(maxCandidates);

    string r1(s1.rbegin(), s1.rend());
    string r2(s2.rbegin(), s2.rend());

    // Generate paths in all four orientations.
    addFamily(s1, s2, seen);
    addFamily(s2, s1, seen);
    addFamily(r2, r1, seen);
    addFamily(r1, r2, seen);

    return static_cast<int>(seen.size());
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p;
    cin >> p;

    while (p--) {
        int n;
        string s1, s2;

        cin >> n >> s1 >> s2;

        cout << gridlandProvinces(s1, s2) << '\n';
    }

    return 0;
}
