/**
 * @file bit_trie.cpp
 * @brief Binary Trie for Maximum/Minimum XOR Queries on Non-Negative Integers
 */

#include <array>
#include <vector>

class BitTrie {
private:
    struct Node {
        std::array<int, 2> next{{-1, -1}};
        int count = 0;
    };

    int max_bit;
    std::vector<Node> nodes;

public:
    explicit BitTrie(int bits = 30) : max_bit(bits), nodes(1) {}

    void insert(long long x) {
        int cur = 0;
        nodes[cur].count++;
        for (int b = max_bit; b >= 0; --b) {
            int bit = static_cast<int>((x >> b) & 1LL);
            if (nodes[cur].next[bit] == -1) {
                nodes[cur].next[bit] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            cur = nodes[cur].next[bit];
            nodes[cur].count++;
        }
    }

    void erase(long long x) {
        int cur = 0;
        nodes[cur].count--;
        for (int b = max_bit; b >= 0; --b) {
            int bit = static_cast<int>((x >> b) & 1LL);
            int nxt = nodes[cur].next[bit];
            if (nxt == -1) return;
            cur = nxt;
            nodes[cur].count--;
        }
    }

    bool empty() const {
        return nodes[0].count == 0;
    }

    long long max_xor(long long x) const {
        if (empty()) return 0;
        int cur = 0;
        long long ans = 0;
        for (int b = max_bit; b >= 0; --b) {
            int bit = static_cast<int>((x >> b) & 1LL);
            int want = bit ^ 1;
            int nxt = nodes[cur].next[want];
            if (nxt != -1 && nodes[nxt].count > 0) {
                ans |= (1LL << b);
                cur = nxt;
            } else {
                cur = nodes[cur].next[bit];
            }
        }
        return ans;
    }

    long long min_xor(long long x) const {
        if (empty()) return 0;
        int cur = 0;
        long long ans = 0;
        for (int b = max_bit; b >= 0; --b) {
            int bit = static_cast<int>((x >> b) & 1LL);
            int nxt = nodes[cur].next[bit];
            if (nxt != -1 && nodes[nxt].count > 0) {
                cur = nxt;
            } else {
                ans |= (1LL << b);
                cur = nodes[cur].next[bit ^ 1];
            }
        }
        return ans;
    }
};
