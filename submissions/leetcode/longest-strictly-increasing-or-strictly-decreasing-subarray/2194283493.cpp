class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        int ans = 1, si = 1, sd = 1;
        if (nums.size() == 0) return 0;
        if (nums.size() == 1) return 1;
        for (int i=0; i < nums.size() - 1; i++){
            if (nums[i] < nums[i+1]) si++;
            if (si > ans) ans = si;
            if (nums[i] >= nums[i+1]) si = 1;
            if (nums[i] > nums[i+1]) sd++;
            if (sd > ans) ans = sd;
            if (nums[i] <= nums[i+1]) sd = 1;
        }
        return ans;
    }
};