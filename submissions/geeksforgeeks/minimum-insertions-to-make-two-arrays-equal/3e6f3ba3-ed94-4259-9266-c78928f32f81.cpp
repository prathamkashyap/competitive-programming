class Solution {
public:
    int minInsAndDel(vector<int>& a, vector<int>& b) {
        int n = a.size();
        int m = b.size();

        vector<int> lis;

        for (int x : a) {
            auto it = lower_bound(b.begin(), b.end(), x);

            if (it == b.end() || *it != x)
                continue;

            int idx = it - b.begin();

            auto pos = lower_bound(lis.begin(), lis.end(), idx);

            if (pos == lis.end())
                lis.push_back(idx);
            else
                *pos = idx;
        }

        int lcs = lis.size();

        return n + m - 2 * lcs;
    }
};