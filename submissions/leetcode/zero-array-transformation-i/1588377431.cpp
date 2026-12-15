class Solution {
public:
    bool isZeroArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        
        long long total_sum = 0;
        for (int num : nums) {
            total_sum += num;
        }
        
        vector<int> max_decrements(n + 1, 0);
        
        for (const auto& query : queries) {
            int l = query[0], r = query[1];
            max_decrements[l]++;
            max_decrements[r + 1]--;
        }
        
        int cumulative_decrements = 0;
        long long total_possible_decrements = 0;
        
        for (int i = 0; i < n; ++i) {
            cumulative_decrements += max_decrements[i];
            
            total_possible_decrements += min(nums[i], cumulative_decrements);
        }
        
        return total_possible_decrements >= total_sum;
    }
};