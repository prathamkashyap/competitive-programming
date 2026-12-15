#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <queue>
#include <algorithm>

using namespace std;

struct Node {
    array<int, 10> next;
    int link;
    int output;

    Node() : link(0), output(0) {
        next.fill(-1);
    }
};

class AhoCorasick {
    vector<Node> trie;

public:
    AhoCorasick() {
        trie.emplace_back();
    }

    void insert(const string& pattern) {
        int v = 0;

        for (char ch : pattern) {
            int d = ch - '0';

            if (trie[v].next[d] == -1) {
                int u = (int)trie.size();
                trie.emplace_back();
                trie[v].next[d] = u;
            }

            v = trie[v].next[d];
        }

        trie[v].output++;
    }

    void build() {
        queue<int> q;

        for (int d = 0; d < 10; ++d) {
            int u = trie[0].next[d];

            if (u == -1) {
                trie[0].next[d] = 0;
            } else {
                trie[u].link = 0;
                q.push(u);
            }
        }

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            trie[v].output += trie[trie[v].link].output;

            for (int d = 0; d < 10; ++d) {
                int u = trie[v].next[d];

                if (u == -1) {
                    trie[v].next[d] =
                        trie[trie[v].link].next[d];
                } else {
                    trie[u].link =
                        trie[trie[v].link].next[d];

                    q.push(u);
                }
            }
        }
    }

    int countMatches(const string& s) const {
        int state = 0;
        int answer = 0;

        for (char ch : s) {
            int d = ch - '0';
            state = trie[state].next[d];
            answer += trie[state].output;
        }

        return answer;
    }
};

string multiplyByTwo(string s) {
    int carry = 0;

    for (int i = (int)s.size() - 1; i >= 0; --i) {
        int value = (s[i] - '0') * 2 + carry;

        s[i] = char('0' + value % 10);
        carry = value / 10;
    }

    if (carry) {
        s.insert(s.begin(), char('0' + carry));
    }

    return s;
}

int twoTwo(string a) {
    static AhoCorasick automaton = []() {
        AhoCorasick ac;
        string power = "1";

        for (int exponent = 0; exponent <= 800; ++exponent) {
            ac.insert(power);
            power = multiplyByTwo(power);
        }

        ac.build();
        return ac;
    }();

    return automaton.countMatches(a);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string a;
        cin >> a;

        cout << twoTwo(a) << '\n';
    }

    return 0;
}
