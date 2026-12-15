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

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

class Solution {
    private static class Fenwick {
        private final int[] bit;

        Fenwick(int n) {
            bit = new int[n + 2];
        }

        void add(int index, int value) {
            for (int i = index + 1; i < bit.length;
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
    }

    private int lca(
        int u,
        int v,
        int[] depth,
        int[][] up
    ) {
        int log = up.length;

        if (depth[u] < depth[v]) {
            int temp = u;
            u = v;
            v = temp;
        }

        int diff = depth[u] - depth[v];

        for (int k = 0; k < log; k++) {
            if (((diff >> k) & 1) != 0) {
                u = up[k][u];
            }
        }

        if (u == v) {
            return u;
        }

        for (int k = log - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }

        return up[0][u];
    }

    public List<Boolean> palindromePath(
        int n,
        int[][] edges,
        String s,
        String[] queries
    ) {
        List<Integer>[] adj = new ArrayList[n];

        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }

        for (int[] edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].add(v);
            adj[v].add(u);
        }

        int log = 32 - Integer.numberOfLeadingZeros(n);

        int[] parent = new int[n];
        int[] depth = new int[n];
        int[] tin = new int[n];
        int[] tout = new int[n];
        int[] prefix = new int[n];

        int timer = 0;
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[]{0, -1, 0});

        while (!stack.isEmpty()) {
            int[] state = stack.pop();

            int u = state[0];
            int p = state[1];
            int exiting = state[2];

            if (exiting == 1) {
                tout[u] = timer - 1;
                continue;
            }

            parent[u] = (p == -1) ? u : p;
            depth[u] = (p == -1) ? 0 : depth[p] + 1;
            tin[u] = timer++;

            int ownMask = 1 << (s.charAt(u) - 'a');
            prefix[u] = ((p == -1) ? 0 : prefix[p]) ^ ownMask;

            stack.push(new int[]{u, p, 1});

            for (int v : adj[u]) {
                if (v != p) {
                    stack.push(new int[]{v, u, 0});
                }
            }
        }

        int[][] up = new int[log][n];
        up[0] = Arrays.copyOf(parent, n);

        for (int k = 1; k < log; k++) {
            for (int u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        Fenwick fenwick = new Fenwick(n);
        char[] chars = s.toCharArray();
        List<Boolean> answer = new ArrayList<>();

        for (String query : queries) {
            String[] parts = query.split("\\s+");
            String operation = parts[0];
            int u = Integer.parseInt(parts[1]);

            if (operation.equals("update")) {
                char c = parts[2].charAt(0);

                int oldMask = 1 << (chars[u] - 'a');
                int newMask = 1 << (c - 'a');
                int delta = oldMask ^ newMask;

                fenwick.rangeXor(tin[u], tout[u], delta);
                chars[u] = c;

            } else {
                int v = Integer.parseInt(parts[2]);
                int ancestor = lca(u, v, depth, up);

                int maskU = prefix[u] ^ fenwick.query(tin[u]);
                int maskV = prefix[v] ^ fenwick.query(tin[v]);
                int ancestorMask = 1 << (chars[ancestor] - 'a');

                int pathMask = maskU ^ maskV ^ ancestorMask;

                answer.add((pathMask & (pathMask - 1)) == 0);
            }
        }

        return answer;
    }
}