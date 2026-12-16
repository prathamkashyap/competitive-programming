#include <iostream>
#include <vector>

using namespace std;

struct Node {
    int child[2];
    int cnt;

    Node() {
        child[0] = child[1] = -1;
        cnt = 0;
    }
};

int query(const vector<Node>& trie, int x, int n) {
    int node = 0;
    int ans = 0;

    for (int bit = 11; bit >= 0; --bit) {
        int xb = (x >> bit) & 1;
        int nb = (n >> bit) & 1;

        if (nb == 1) {
            int same = trie[node].child[xb];

            if (same != -1)
                ans += trie[same].cnt;

            node = trie[node].child[xb ^ 1];

            if (node == -1)
                break;
        } else {
            node = trie[node].child[xb];

            if (node == -1)
                break;
        }
    }

    if (node != -1)
        ans += trie[node].cnt;

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<Node> trie(1);

        for (int x = 1; x <= N; ++x) {
            int node = 0;
            ++trie[node].cnt;

            for (int bit = 11; bit >= 0; --bit) {
                int b = (x >> bit) & 1;

                if (trie[node].child[b] == -1) {
                    trie[node].child[b] = (int)trie.size();
                    trie.emplace_back();
                }

                node = trie[node].child[b];
                ++trie[node].cnt;
            }
        }

        long long ordered = 0;

        for (int x = 1; x <= N; ++x)
            ordered += query(trie, x, N);

        long long ans = (ordered - N) / 2;

        cout << ans << '\n';
    }

    return 0;
}