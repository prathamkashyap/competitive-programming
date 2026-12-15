class Solution {
public:
    vector<int> optimalArray(vector<int>& arr) {
        int n = arr.size();
        vector<int> ans(n, 0);
        long long cost = 0;

        for (int i = 1; i < n; i++) {
            cost += (long long)arr[i] - arr[i / 2];
            ans[i] = cost;
        }

        return ans;
    }
};