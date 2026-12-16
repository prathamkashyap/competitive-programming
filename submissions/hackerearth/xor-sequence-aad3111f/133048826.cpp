#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

const int MAXN = 20005;
const int MAX_BITS = 30; // Since a_i <= 10^9 < 2^30
const int MAX_NODES = MAXN * 35;

// Persistent Trie arrays
int trie[MAX_NODES][2];
int root[MAXN];
int node_cnt = 0;

int insert_persistent(int prev_node, int val) {
    int curr_root = ++node_cnt;
    int curr = curr_root;
    int prev = prev_node;

    for (int b = MAX_BITS - 1; b >= 0; --b) {
        int bit = (val >> b) & 1;
        trie[curr][0] = trie[prev][0];
        trie[curr][1] = trie[prev][1];
        trie[curr][bit] = ++node_cnt;

        curr = trie[curr][bit];
        prev = trie[prev][bit];
    }
    return curr_root;
}

// Query max XOR with `val` using elements inserted after `left_root` up to `right_root`
int query_persistent(int left_root, int right_root, int val) {
    int ans = 0;
    int l_node = left_root;
    int r_node = right_root;

    for (int b = MAX_BITS - 1; b >= 0; --b) {
        int bit = (val >> b) & 1;
        int want = bit ^ 1;

        // Check if a node exists in the version range (right_root - left_root)
        if (trie[r_node][want] > trie[l_node][want]) {
            ans |= (1 << b);
            l_node = trie[l_node][want];
            r_node = trie[r_node][want];
        } else {
            l_node = trie[l_node][bit];
            r_node = trie[r_node][bit];
        }
    }
    return ans;
}

// Temporary Trie for precomputation
int temp_trie[MAXN * 32][2];
int temp_cnt = 0;

void reset_temp() {
    for (int i = 0; i <= temp_cnt; ++i) {
        temp_trie[i][0] = temp_trie[i][1] = 0;
    }
    temp_cnt = 0;
}

void insert_temp(int val) {
    int curr = 0;
    for (int b = MAX_BITS - 1; b >= 0; --b) {
        int bit = (val >> b) & 1;
        if (!temp_trie[curr][bit]) {
            temp_trie[curr][bit] = ++temp_cnt;
        }
        curr = temp_trie[curr][bit];
    }
}

int query_temp(int val) {
    int curr = 0, ans = 0;
    for (int b = MAX_BITS - 1; b >= 0; --b) {
        int bit = (val >> b) & 1;
        int want = bit ^ 1;
        if (temp_trie[curr][want]) {
            ans |= (1 << b);
            curr = temp_trie[curr][want];
        } else {
            curr = temp_trie[curr][bit];
        }
    }
    return ans;
}

int P[MAXN];
int best_block[160][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long t;
    if (!(cin >> n >> m >> t)) return 0;

    P[0] = 0;
    for (int i = 1; i <= n; ++i) {
        int a;
        cin >> a;
        P[i] = P[i - 1] ^ a;
    }

    // 1. Build Persistent Trie on P[0..n] (1-indexed versions: version i+1 stores P[0..i])
    root[0] = 0;
    for (int i = 0; i <= n; ++i) {
        root[i + 1] = insert_persistent(root[i], P[i]);
    }

    // 2. Precompute best_block[b][r] for block starts
    int B = max(1, (int)sqrt(n + 1));
    int num_blocks = (n + B) / B;

    for (int b = 0; b < num_blocks; ++b) {
        int start = b * B;
        reset_temp();
        int cur_max = 0;
        for (int r = start; r <= n; ++r) {
            insert_temp(P[r]);
            cur_max = max(cur_max, query_temp(P[r]));
            best_block[b][r] = cur_max;
        }
    }

    // 3. Process m online queries
    long long ans = 0;
    for (int q = 0; q < m; ++q) {
        long long x, y;
        cin >> x >> y;

        long long u = ((x + ans * t) % n) + 1;
        long long v = ((y + ans * t) % n) + 1;

        int l = min(u, v);
        int r = max(u, v);

        // We want max(P[i] ^ P[j]) for l - 1 <= i <= j <= r
        int L = l - 1;
        int R = r;

        int block_L = L / B;
        int block_R = R / B;
        int res = 0;

        if (block_L == block_R) {
            for (int i = L; i <= R; ++i) {
                res = max(res, query_persistent(root[L], root[R + 1], P[i]));
            }
        } else {
            int next_block = block_L + 1;
            int split = next_block * B;
            res = best_block[next_block][R];

            for (int i = L; i < split; ++i) {
                res = max(res, query_persistent(root[L], root[R + 1], P[i]));
            }
        }

        ans = res;
        cout << ans << '\n';
    }

    return 0;
}
