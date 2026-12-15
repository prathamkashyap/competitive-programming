class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int maxValue = *max_element(nums.begin(), nums.end());
        int longest = 0, current = 0;

        for (int val : nums) {
            if (val == maxValue) {
                current++;
                longest = max(longest, current);
            } else {
                current = 0;
            }
        }

        return longest;
    }
};