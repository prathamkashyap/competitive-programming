class Solution {
public:
    int maximumLength(vector<int>& nums, int k) {
        int max_len = 0;
        
        for (int target = 0; target < k; target++) {
            unordered_map<int, int> dp;
            for (int num : nums) {
                int mod = num % k;
                int prev_mod = (target - mod + k) % k;
                
                if (dp.find(prev_mod) != dp.end()) {
                    dp[mod] = max(dp[mod], dp[prev_mod] + 1);
                } else {
                    dp[mod] = max(dp[mod], 1);
                }
            }
            
            for (auto& p : dp) {
                max_len = max(max_len, p.second);
            }
        }
        
        return max_len;
    }
};