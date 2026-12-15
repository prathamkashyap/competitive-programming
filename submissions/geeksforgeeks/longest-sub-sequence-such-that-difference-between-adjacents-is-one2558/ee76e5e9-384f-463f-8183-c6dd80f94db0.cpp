class Solution {
  public:
    int longestSubseq(vector<int>& arr) {
        int n = arr.size();
        int ans = 1;
        vector<int> dp(1000002, 0);
        
        for (int x : arr) {
            dp[x] = max(dp[x], 1 + max(dp[x-1], dp[x+1]));
            ans = max(ans, dp[x]);
        }
        return ans;
    }
};