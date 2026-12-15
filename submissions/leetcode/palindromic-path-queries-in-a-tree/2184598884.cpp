/*
-------------------------------------------------------
Problem : 3841. Palindromic Path Queries in a Tree
Approach: Binary Lifting + Euler Tour + XOR Fenwick Tree
Pattern : Tree / LCA / Bit Manipulation / Range Updates

Preprocessing: O(n log n)
Each query  : O(log n)
Each update : O(log n)
Aux Space   : O(n log n)

Key Insight:
Changing a node's character XOR-updates the root
prefix masks of every node in its subtree.
Euler intervals and a Fenwick tree handle these
updates efficiently.
-------------------------------------------------------
*/

#include <vector>
#include <string>
#include <sstream>
#include <stack>
#include <tuple>

using namespace std;

class Solution {
private:
    struct Fenwick {
        vector<int> bit;

        Fenwick(int n) : bit(n + 2, 0) {}

        void add(int index, int value) {
            for (int i = index + 1; i < (int)bit.size();
                 i += i & -i) {
                bit[i] ^= value;
            }
        }

        int query(int index) {
            int result = 0;

            for (int i = index + 1; i > 0; i -= i & -i) {
                result ^= bit[i];
            }

            return result;
        }

        void rangeXor(int left, int right, int value) {
            if (value == 0) {
                return;
            }

            add(left, value);
            add(right + 1, value);
        }
    };

    int lca(int u, int v, const vector<int>& depth,
            const vector<vector<int>>& up) {
        int LOG = up.size();

        if (depth[u] < depth[v]) {
            swap(u, v);
        }

        int diff = depth[u] - depth[v];

        for (int k = 0; k < LOG; k++) {
            if ((diff >> k) & 1) {
                u = up[k][u];
            }
        }

        if (u == v) {
            return u;
        }

        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }

        return up[0][u];
    }

public:
    vector<bool> palindromePath(
        int n,
        vector<vector<int>>& edges,
        string s,
        vector<string>& queries
    ) {
        vector<vector<int>> adj(n);

        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int LOG = 1;

        while ((1 << LOG) <= n) {
            LOG++;
        }

        vector<int> parent(n, 0);
        vector<int> depth(n, 0);
        vector<int> tin(n, 0);
        vector<int> tout(n, 0);
        vector<int> prefix(n, 0);

        int timer = 0;

        stack<tuple<int, int, bool>> st;
        st.push({0, -1, false});

        while (!st.empty()) {
            auto [u, p, exiting] = st.top();
            st.pop();

            if (exiting) {
                tout[u] = timer - 1;
                continue;
            }

            parent[u] = (p == -1 ? u : p);
            depth[u] = (p == -1 ? 0 : depth[p] + 1);
            tin[u] = timer++;

            int ownMask = 1 << (s[u] - 'a');
            prefix[u] = (p == -1 ? 0 : prefix[p]) ^ ownMask;

            st.push({u, p, true});

            for (int v : adj[u]) {
                if (v != p) {
                    st.push({v, u, false});
                }
            }
        }

        vector<vector<int>> up(LOG, vector<int>(n, 0));
        up[0] = parent;

        for (int k = 1; k < LOG; k++) {
            for (int u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        Fenwick fenwick(n);
        vector<bool> answer;

        for (const string& q : queries) {
            istringstream iss(q);
            string type;
            int u;

            iss >> type >> u;

            if (type == "update") {
                char c;
                iss >> c;

                int oldMask = 1 << (s[u] - 'a');
                int newMask = 1 << (c - 'a');
                int delta = oldMask ^ newMask;

                fenwick.rangeXor(tin[u], tout[u], delta);
                s[u] = c;
            } else {
                int v;
                iss >> v;

                int ancestor = lca(u, v, depth, up);

                int maskU = prefix[u] ^ fenwick.query(tin[u]);
                int maskV = prefix[v] ^ fenwick.query(tin[v]);
                int ancestorMask = 1 << (s[ancestor] - 'a');

                int pathMask = maskU ^ maskV ^ ancestorMask;

                answer.push_back(
                    (pathMask & (pathMask - 1)) == 0
                );
            }
        }

        return answer;
    }
};