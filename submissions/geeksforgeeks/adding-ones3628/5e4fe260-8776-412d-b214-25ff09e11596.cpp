class Solution {
public:
    vector<int> update(int n, vector<int>& updates) {
        vector<int> freq(n + 1, 0);

        for (int x : updates)
            freq[x]++;

        vector<int> ans(n);
        int current = 0;

        for (int i = 1; i <= n; i++) {
            current += freq[i];
            ans[i - 1] = current;
        }

        return ans;
    }
};