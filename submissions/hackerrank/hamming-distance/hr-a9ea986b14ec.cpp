#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct BitString {
    int n;
    int num_words;
    vector<uint64_t> w;

    explicit BitString(const string& s)
        : n(static_cast<int>(s.size())),
          num_words((n + 63) / 64 + 2),
          w(num_words, 0ULL) {
        for (int i = 0; i < n; ++i) {
            if (s[i] == 'a') {
                setBit(i);
            }
        }
    }
    static inline uint64_t reverseBits64(uint64_t x) {
    x = ((x >> 1) & 0x5555555555555555ULL) |
        ((x & 0x5555555555555555ULL) << 1);

    x = ((x >> 2) & 0x3333333333333333ULL) |
        ((x & 0x3333333333333333ULL) << 2);

    x = ((x >> 4) & 0x0F0F0F0F0F0F0F0FULL) |
        ((x & 0x0F0F0F0F0F0F0F0FULL) << 4);

    x = ((x >> 8) & 0x00FF00FF00FF00FFULL) |
        ((x & 0x00FF00FF00FF00FFULL) << 8);

    x = ((x >> 16) & 0x0000FFFF0000FFFFULL) |
        ((x & 0x0000FFFF0000FFFFULL) << 16);

    x = (x >> 32) | (x << 32);

    return x;
}

static inline uint64_t reverseLowBits(uint64_t x, int len) {
    return reverseBits64(x) >> (64 - len);
}
    inline bool getBit(int idx) const {
        return ((w[idx >> 6] >> (idx & 63)) & 1ULL) != 0ULL;
    }

    inline void setBit(int idx) {
        w[idx >> 6] |= (1ULL << (idx & 63));
    }

    inline void clearBit(int idx) {
        w[idx >> 6] &= ~(1ULL << (idx & 63));
    }

    inline void writeBit(int idx, bool val) {
        if (val) setBit(idx);
        else clearBit(idx);
    }

    // Reads up to 64 bits starting at 0-indexed `pos` (1 <= len <= 64).
    inline uint64_t read64(int pos, int len) const {
        int wi = pos >> 6;
        int off = pos & 63;
        uint64_t val = (off == 0) ? w[wi] : ((w[wi] >> off) | (w[wi + 1] << (64 - off)));
        if (len < 64) {
            val &= ((1ULL << len) - 1ULL);
        }
        return val;
    }

    // Writes `len` bits (1 <= len <= 64) from `val` starting at 0-indexed `pos`.
    inline void write64(int pos, int len, uint64_t val) {
        if (len < 64) {
            val &= ((1ULL << len) - 1ULL);
        }
        int wi = pos >> 6;
        int off = pos & 63;

        if (off == 0) {
            uint64_t mask = (len == 64) ? ~0ULL : ((1ULL << len) - 1ULL);
            w[wi] = (w[wi] & ~mask) | val;
        } else {
            int first_bits = min(len, 64 - off);
            uint64_t mask1 = ((1ULL << first_bits) - 1ULL) << off;
            w[wi] = (w[wi] & ~mask1) | ((val << off) & mask1);

            int rem_bits = len - first_bits;
            if (rem_bits > 0) {
                uint64_t mask2 = (1ULL << rem_bits) - 1ULL;
                w[wi + 1] = (w[wi + 1] & ~mask2) | ((val >> first_bits) & mask2);
            }
        }
    }

    // C l r ch (1-indexed)
    void assignRange(int l, int r, char ch) {
        int L = l - 1;
        int R = r - 1;
        if (L > R) return;

        bool to_a = (ch == 'a');
        int wL = L >> 6;
        int wR = R >> 6;
        int bL = L & 63;
        int bR = R & 63;

        uint64_t maskL = (~0ULL) << bL;
        uint64_t maskR = (~0ULL) >> (63 - bR);

        if (wL == wR) {
            uint64_t m = maskL & maskR;
            if (to_a) w[wL] |= m;
            else w[wL] &= ~m;
            return;
        }

        if (to_a) {
            w[wL] |= maskL;
            for (int i = wL + 1; i < wR; ++i) w[i] = ~0ULL;
            w[wR] |= maskR;
        } else {
            w[wL] &= ~maskL;
            for (int i = wL + 1; i < wR; ++i) w[i] = 0ULL;
            w[wR] &= ~maskR;
        }
    }

    // R l r (1-indexed)
    void reverseRange(int l, int r) {
    int L = l - 1;
    int R = r - 1;

    while (L < R) {
        int k = min(64, (R - L + 1) / 2);

        uint64_t left = read64(L, k);
        uint64_t right = read64(R - k + 1, k);

        write64(L, k, reverseLowBits(right, k));
        write64(R - k + 1, k, reverseLowBits(left, k));

        L += k;
        R -= k;
    }
}

    // S l1 r1 l2 r2 (1-indexed, 1 <= l1 <= r1 < l2 <= r2 <= N)
    void swapFragments(int l1, int r1, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        int mid_len = (l2 - 1) - (r1 + 1) + 1; // inclusive count of middle elements

        vector<uint64_t> words1((len1 + 63) / 64, 0ULL);
        for (int off = 0, idx = 0; off < len1; off += 64, ++idx) {
            words1[idx] = read64(l1 - 1 + off, min(64, len1 - off));
        }

        vector<uint64_t> words2((len2 + 63) / 64, 0ULL);
        for (int off = 0, idx = 0; off < len2; off += 64, ++idx) {
            words2[idx] = read64(l2 - 1 + off, min(64, len2 - off));
        }

        vector<uint64_t> words_mid;
        if (mid_len > 0) {
            words_mid.assign((mid_len + 63) / 64, 0ULL);
            for (int off = 0, idx = 0; off < mid_len; off += 64, ++idx) {
                words_mid[idx] = read64(r1 + off, min(64, mid_len - off));
            }
        }

        int cur = l1 - 1;
        for (int off = 0, idx = 0; off < len2; off += 64, ++idx) {
            int chunk = min(64, len2 - off);
            write64(cur, chunk, words2[idx]);
            cur += chunk;
        }

        if (mid_len > 0) {
            for (int off = 0, idx = 0; off < mid_len; off += 64, ++idx) {
                int chunk = min(64, mid_len - off);
                write64(cur, chunk, words_mid[idx]);
                cur += chunk;
            }
        }

        for (int off = 0, idx = 0; off < len1; off += 64, ++idx) {
            int chunk = min(64, len1 - off);
            write64(cur, chunk, words1[idx]);
            cur += chunk;
        }
    }

    // W l r (1-indexed)
    void printRange(int l, int r) const {
        string out;
        out.reserve(r - l + 1);
        for (int i = l - 1; i < r; ++i) {
            out.push_back(getBit(i) ? 'a' : 'b');
        }
        cout << out << '\n';
    }

    // H l1 l2 len (1-indexed)
    int hammingDistance(int l1, int l2, int len) const {
        int p1 = l1 - 1;
        int p2 = l2 - 1;
        int rem = len;
        int diff = 0;

        while (rem > 0) {
            int chunk = min(64, rem);
            uint64_t a = read64(p1, chunk);
            uint64_t b = read64(p2, chunk);
            diff += __builtin_popcountll(a ^ b);
            p1 += chunk;
            p2 += chunk;
            rem -= chunk;
        }
        return diff;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string s;
    if (!(cin >> n >> s >> m)) return 0;

    BitString bs(s);

    while (m--) {
        char type;
        cin >> type;

        if (type == 'C') {
            int l, r;
            char ch;
            cin >> l >> r >> ch;
            bs.assignRange(l, r, ch);
        } else if (type == 'S') {
            int l1, r1, l2, r2;
            cin >> l1 >> r1 >> l2 >> r2;
            bs.swapFragments(l1, r1, l2, r2);
        } else if (type == 'R') {
            int l, r;
            cin >> l >> r;
            bs.reverseRange(l, r);
        } else if (type == 'W') {
            int l, r;
            cin >> l >> r;
            bs.printRange(l, r);
        } else if (type == 'H') {
            int l1, l2, len;
            cin >> l1 >> l2 >> len;
            cout << bs.hammingDistance(l1, l2, len) << '\n';
        }
    }

    return 0;
}
