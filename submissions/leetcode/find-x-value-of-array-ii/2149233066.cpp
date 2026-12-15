/*
-------------------------------------------------------
Problem 3525. Find X Value of Array II

Approach : Segment Tree
Pattern  : Segment Tree, Range Query, Point Update

Time      : O(k * (n + q log n))
Aux Space : O(n * k)
Output    : O(q)

Key Insight:
For every segment tree node store:

    prod     -> product of the segment modulo k
    cnt[r]   -> number of non-empty prefixes whose
                product % k == r

When merging left and right:

1. Prefixes entirely inside the left segment keep
   their remainder.

2. A prefix extending into the right segment has:

       remainder = (left.prod * rightRemainder) % k

Each query:
- Permanently updates nums[index].
- Queries the segment [start, n - 1].
- Returns cnt[x].

The value of k is at most 5, so each merge takes O(k).

-------------------------------------------------------
*/

class Solution {
    struct Node {
        int prod;
        int cnt[5];

        Node(int k = 1) {
            prod = 1 % k;

            for (int i = 0; i < 5; i++)
                cnt[i] = 0;
        }
    };

    class SegmentTree {
    private:
        int n, k;
        vector<Node> tree;

        Node merge(const Node& left, const Node& right) {
            Node node(k);

            node.prod = (1LL * left.prod * right.prod) % k;

            for (int r = 0; r < k; r++)
                node.cnt[r] = left.cnt[r];

            for (int r = 0; r < k; r++) {
                int newRemainder = (1LL * left.prod * r) % k;
                node.cnt[newRemainder] += right.cnt[r];
            }

            return node;
        }

        void build(vector<int>& nums, int index, int left, int right) {
            if (left == right) {
                tree[index] = Node(k);

                int value = nums[left] % k;

                tree[index].prod = value;
                tree[index].cnt[value] = 1;

                return;
            }

            int mid = left + (right - left) / 2;

            build(nums, 2 * index, left, mid);
            build(nums, 2 * index + 1, mid + 1, right);

            tree[index] = merge(tree[2 * index],
                                tree[2 * index + 1]);
        }

        void update(int index, int left, int right,
                    int pos, int value) {
            if (left == right) {
                tree[index] = Node(k);

                value %= k;

                tree[index].prod = value;
                tree[index].cnt[value] = 1;

                return;
            }

            int mid = left + (right - left) / 2;

            if (pos <= mid)
                update(2 * index, left, mid, pos, value);
            else
                update(2 * index + 1, mid + 1, right, pos, value);

            tree[index] = merge(tree[2 * index],
                                tree[2 * index + 1]);
        }

        Node query(int index, int left, int right,
                   int ql, int qr) {
            if (ql <= left && right <= qr)
                return tree[index];

            if (right < ql || left > qr)
                return Node(k);

            int mid = left + (right - left) / 2;

            Node leftNode = query(2 * index, left, mid, ql, qr);
            Node rightNode = query(2 * index + 1, mid + 1, right, ql, qr);

            return merge(leftNode, rightNode);
        }

    public:
        SegmentTree(vector<int>& nums, int k) {
            this->n = nums.size();
            this->k = k;

            tree.resize(4 * n, Node(k));

            build(nums, 1, 0, n - 1);
        }

        void update(int pos, int value) {
            update(1, 0, n - 1, pos, value);
        }

        Node query(int left, int right) {
            return query(1, 0, n - 1, left, right);
        }
    };

public:
    vector<int> resultArray(vector<int>& nums,
                            int k,
                            vector<vector<int>>& queries) {
        auto veltrunigo = nums;

        int n = nums.size();

        SegmentTree tree(nums, k);

        vector<int> ans;

        for (auto& query : queries) {
            int index = query[0];
            int value = query[1];
            int start = query[2];
            int x = query[3];

            tree.update(index, value);

            Node result = tree.query(start, n - 1);

            ans.push_back(result.cnt[x]);
        }

        return ans;
    }
};