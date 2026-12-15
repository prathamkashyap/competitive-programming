class Solution {
public:
    int gcd(int a, int b) {
        while (b) {
            int t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    vector<int> processQueries(vector<int>& arr, vector<vector<int>>& queries) {
        int n = arr.size();
        int size = 1;

        while (size < n)
            size <<= 1;

        vector<int> tree(2 * size, 0);

        for (int i = 0; i < n; i++)
            tree[size + i] = arr[i];

        for (int i = size - 1; i >= 1; i--)
            tree[i] = gcd(tree[2 * i], tree[2 * i + 1]);

        auto update = [&](int index, int value) {
            int p = size + index;
            tree[p] = value;

            p >>= 1;

            while (p) {
                tree[p] = gcd(tree[2 * p], tree[2 * p + 1]);
                p >>= 1;
            }
        };

        auto query = [&](int left, int right) {
            left += size;
            right += size;

            int ansLeft = 0;
            int ansRight = 0;

            while (left <= right) {
                if (left & 1)
                    ansLeft = gcd(ansLeft, tree[left++]);

                if (!(right & 1))
                    ansRight = gcd(tree[right--], ansRight);

                left >>= 1;
                right >>= 1;
            }

            return gcd(ansLeft, ansRight);
        };

        vector<int> ans;

        for (auto& q : queries) {
            if (q[0] == 0) {
                ans.push_back(query(q[1], q[2]));
            } else {
                update(q[1], q[2]);
            }
        }

        return ans;
    }
};