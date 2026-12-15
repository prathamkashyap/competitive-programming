#include <iostream>
#include <vector>
#include <string>
#include <array>

using namespace std;
using ll = long long;

const ll MOD = 1000000007LL;

struct Node {
    int len;
    int link;
    array<int, 26> next;
    ll occ;

    Node(int length = 0) : len(length), link(0), occ(0) {
        next.fill(0);
    }
};

ll palindromicBorders(const string& s) {
    int n = (int)s.size();

    vector<Node> tree;
    tree.reserve(n + 2);

    // Root 0: imaginary palindrome of length -1.
    tree.emplace_back(-1);

    // Root 1: empty palindrome of length 0.
    tree.emplace_back(0);

    tree[0].link = 0;
    tree[1].link = 0;

    int last = 1;

    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';
        int cur = last;

        // Find the longest suffix palindrome that can
        // be extended by s[i] on both sides.
        while (true) {
            int left = i - 1 - tree[cur].len;

            if (left >= 0 && s[left] == s[i]) {
                break;
            }

            cur = tree[cur].link;
        }

        if (tree[cur].next[c] == 0) {
            int newNode = (int)tree.size();
            tree.emplace_back(tree[cur].len + 2);

            tree[newNode].link = 1;

            if (tree[newNode].len > 1) {
                int linkCandidate = tree[cur].link;

                while (true) {
                    int left =
                        i - 1 - tree[linkCandidate].len;

                    if (left >= 0 && s[left] == s[i]) {
                        break;
                    }

                    linkCandidate = tree[linkCandidate].link;
                }

                tree[newNode].link =
                    tree[linkCandidate].next[c];
            }

            tree[cur].next[c] = newNode;
        }

        last = tree[cur].next[c];

        // Count the longest palindromic suffix ending here.
        tree[last].occ++;
    }

    // Propagate occurrence counts to shorter palindromic
    // suffixes using suffix links.
    for (int i = (int)tree.size() - 1; i >= 2; --i) {
        tree[tree[i].link].occ += tree[i].occ;
    }

    // Every pair of occurrences of a palindrome P
    // defines one substring having P as a palindromic border.
    ll answer = 0;

    for (int i = 2; i < (int)tree.size(); ++i) {
        ll count = tree[i].occ;
        ll pairs = count * (count - 1) / 2;

        answer = (answer + pairs) % MOD;
    }

    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    cout << palindromicBorders(s) << '\n';

    return 0;
}
