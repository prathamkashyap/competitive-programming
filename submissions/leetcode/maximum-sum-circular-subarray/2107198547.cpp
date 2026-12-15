class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int totalSum = 0;

        int currentMax = 0;
        int maxSum = nums[0];

        int currentMin = 0;
        int minSum = nums[0];

        for (int x : nums) {
            currentMax = max(currentMax + x, x);
            maxSum = max(maxSum, currentMax);

            currentMin = min(currentMin + x, x);
            minSum = min(minSum, currentMin);

            totalSum += x;
        }

        if (maxSum < 0) {
            return maxSum;
        }

        return max(maxSum, totalSum - minSum);
    }
    
};