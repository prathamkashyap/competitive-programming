/*
-------------------------------------------------------
Problem 2916. Subarrays Distinct Element Sum of Squares II

Approach : Lazy Propagation Segment Tree
Pattern  : Arrays, Hashing, Range Updates

Time      : O(n log n) expected
Aux Space : O(n)

Key Insight:
For each right endpoint i, increase the distinct count
of subarrays whose starting index is greater than the
previous occurrence of nums[i].

Maintain the sum and sum of squares of these counts
using lazy propagation.

If each value increases by x:
    newSum   = sum + x * len
    newSqSum = sqSum + 2*x*sum + x*x*len

-------------------------------------------------------
*/

#include <vector>
#include <unordered_map>

using namespace std;

class SegmentTree {
private:
    static constexpr long long MOD = 1000000007LL;

    int n;
    vector<long long> sum, sqSum, lazy;

    void apply(int node, int l, int r, long long value) {
        long long len = r - l + 1;
        long long oldSum = sum[node];

        sqSum[node] = (
            sqSum[node]
            + 2LL * value * oldSum
            + value * value * len
        ) % MOD;

        sum[node] = (oldSum + value * len) % MOD;
        lazy[node] += value;
    }

    void push(int node, int l, int r) {
        if (lazy[node] == 0 || l == r) {
            return;
        }

        int mid = l + (r - l) / 2;

        apply(node * 2, l, mid, lazy[node]);
        apply(node * 2 + 1, mid + 1, r, lazy[node]);

        lazy[node] = 0;
    }

    void update(int node, int l, int r, int ql, int qr) {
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

        sum[node] = (sum[node * 2] + sum[node * 2 + 1]) % MOD;

        sqSum[node] = (
            sqSum[node * 2] + sqSum[node * 2 + 1]
        ) % MOD;
    }

public:
    SegmentTree(int size) : n(size) {
        sum.assign(4 * n, 0);
        sqSum.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void addRange(int l, int r) {
        if (l <= r) {
            update(1, 0, n - 1, l, r);
        }
    }

    long long getSquareSum() const {
        return sqSum[1];
    }
};

class Solution {
public:
    int sumCounts(vector<int>& nums) {
        static constexpr long long MOD = 1000000007LL;

        int n = nums.size();
        long long ans = 0;

        unordered_map<int, int> lastSeen;
        SegmentTree tree(n);

        for (int i = 0; i < n; i++) {
            int prev = -1;

            auto it = lastSeen.find(nums[i]);
            if (it != lastSeen.end()) {
                prev = it->second;
            }

            tree.addRange(prev + 1, i);

            lastSeen[nums[i]] = i;

            ans = (ans + tree.getSquareSum()) % MOD;
        }

        return static_cast<int>(ans);
    }
};