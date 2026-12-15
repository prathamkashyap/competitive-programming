class Solution {
public:
    bool hasIncreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int currentLength = 1;
        int prevLength = 0;
        
        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                currentLength++;
            } else {
                prevLength = currentLength;
                currentLength = 1;
            }
            
            // Check if we can form two adjacent subarrays of length k
            if (currentLength >= 2 * k || (prevLength >= k && currentLength >= k)) {
                return true;
            }
        }
        
        return false;
    }
};
