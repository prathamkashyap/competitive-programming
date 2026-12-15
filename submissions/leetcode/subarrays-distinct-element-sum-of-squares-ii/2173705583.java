/*
-------------------------------------------------------
Problem 2916. Subarrays Distinct Element Sum of Squares II

Approach : Lazy Propagation Segment Tree
Pattern  : Arrays, Hashing, Range Updates

Time      : O(n log n) expected
Aux Space : O(n)

-------------------------------------------------------
*/

import java.util.HashMap;
import java.util.Map;

class SegmentTree {
    private static final long MOD = 1_000_000_007L;

    private final int n;
    private final long[] sum;
    private final long[] sqSum;
    private final long[] lazy;

    SegmentTree(int n) {
        this.n = n;
        sum = new long[4 * n];
        sqSum = new long[4 * n];
        lazy = new long[4 * n];
    }

    private void apply(int node, int l, int r, long value) {
        long len = r - l + 1L;
        long oldSum = sum[node];

        sqSum[node] = (
            sqSum[node]
            + 2L * value * oldSum
            + (value * value % MOD) * len
        ) % MOD;

        sum[node] = (oldSum + value * len) % MOD;
        lazy[node] += value;
    }

    private void push(int node, int l, int r) {
        if (lazy[node] == 0 || l == r) {
            return;
        }

        int mid = l + (r - l) / 2;

        apply(node * 2, l, mid, lazy[node]);
        apply(node * 2 + 1, mid + 1, r, lazy[node]);

        lazy[node] = 0;
    }

    private void update(
        int node, int l, int r, int ql, int qr
    ) {
        if (qr < l || r < ql) {
            return;
        }

        if (ql <= l && r <= qr) {
            apply(node, l, r, 1);
            return;
        }

        push(node, l, r);

        int mid = l + (r - l) / 2;

        update(node * 2, l, mid, ql, qr);
        update(node * 2 + 1, mid + 1, r, ql, qr);

        sum[node] = (
            sum[node * 2] + sum[node * 2 + 1]
        ) % MOD;

        sqSum[node] = (
            sqSum[node * 2] + sqSum[node * 2 + 1]
        ) % MOD;
    }

    public void addRange(int l, int r) {
        if (l <= r) {
            update(1, 0, n - 1, l, r);
        }
    }

    public long getSquareSum() {
        return sqSum[1];
    }
}

class Solution {
    public int sumCounts(int[] nums) {
        final long MOD = 1_000_000_007L;

        int n = nums.length;
        long ans = 0;

        Map<Integer, Integer> lastSeen = new HashMap<>();
        SegmentTree tree = new SegmentTree(n);

        for (int i = 0; i < n; i++) {
            int prev = lastSeen.getOrDefault(nums[i], -1);

            tree.addRange(prev + 1, i);
            lastSeen.put(nums[i], i);

            ans = (ans + tree.getSquareSum()) % MOD;
        }

        return (int) ans;
    }
}