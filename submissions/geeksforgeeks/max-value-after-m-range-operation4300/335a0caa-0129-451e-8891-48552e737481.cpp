class Solution {
public:
    long long findMax(int n, vector<int>& a, vector<int>& b, vector<int>& k) {
        vector<long long> diff(n + 1, 0);

        for (int i = 0; i < (int)a.size(); i++) {
            diff[a[i]] += k[i];
            diff[b[i] + 1] -= k[i];
        }

        long long cur = 0;
        long long ans = 0;

        for (int i = 0; i < n; i++) {
            cur += diff[i];
            ans = max(ans, cur);
        }

        return ans;
    }
};