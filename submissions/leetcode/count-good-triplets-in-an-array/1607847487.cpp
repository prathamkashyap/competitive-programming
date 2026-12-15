class Solution {
public:
    long long goodTriplets(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> pos(n);
        for (int i = 0; i < n; ++i)
            pos[nums2[i]] = i;

        vector<int> index(n);
        for (int i = 0; i < n; ++i)
            index[i] = pos[nums1[i]];

        vector<int> BIT(n + 2, 0);

        auto update = [&](int x) {
            for (++x; x <= n + 1; x += x & -x)
                BIT[x]++;
        };

        auto query = [&](int x) {
            int res = 0;
            for (++x; x > 0; x -= x & -x)
                res += BIT[x];
            return res;
        };

        vector<long long> left(n), right(n);

        for (int i = 0; i < n; ++i) {
            left[i] = query(index[i] - 1);
            update(index[i]);
        }

        fill(BIT.begin(), BIT.end(), 0);

        for (int i = n - 1; i >= 0; --i) {
            right[i] = query(n - 1) - query(index[i]);
            update(index[i]);
        }

        long long res = 0;
        for (int i = 0; i < n; ++i)
            res += left[i] * right[i];

        return res;
    }
};
