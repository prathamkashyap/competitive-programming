class Solution {
public:
    int countSubstring(string& s) {
        int n = s.size();
        int offset = n + 1;
        vector<int> bit(2 * n + 3, 0);

        auto update = [&](int idx) {
            while (idx < (int)bit.size()) {
                bit[idx]++;
                idx += idx & -idx;
            }
        };

        auto query = [&](int idx) {
            int count = 0;

            while (idx > 0) {
                count += bit[idx];
                idx -= idx & -idx;
            }

            return count;
        };

        int prefix = 0;
        long long ans = 0;

        update(offset);

        for (char ch : s) {
            prefix += (ch == '1' ? 1 : -1);

            int idx = prefix + offset;
            ans += query(idx - 1);
            update(idx);
        }

        return (int)ans;
    }
};