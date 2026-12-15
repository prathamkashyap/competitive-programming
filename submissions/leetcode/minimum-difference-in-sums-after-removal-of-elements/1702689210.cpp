class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        int n = nums.size() / 3;
        
        vector<long long> leftMin(3 * n);
        vector<long long> rightMax(3 * n);
        
        priority_queue<int> minHeap;
        long long currSum = 0;
        
        for (int i = 0; i < 3 * n; i++) {
            minHeap.push(nums[i]);
            currSum += nums[i];
            
            if (minHeap.size() > n) {
                currSum -= minHeap.top();
                minHeap.pop();
            }
            
            if (minHeap.size() == n) {
                leftMin[i] = currSum;
            }
        }
        
        priority_queue<int, vector<int>, greater<int>> maxHeap;
        currSum = 0;
        
        for (int i = 3 * n - 1; i >= 0; i--) {
            maxHeap.push(nums[i]);
            currSum += nums[i];
            
            if (maxHeap.size() > n) {
                currSum -= maxHeap.top();
                maxHeap.pop();
            }
            
            if (maxHeap.size() == n) {
                rightMax[i] = currSum;
            }
        }
        
        long long result = LLONG_MAX;
        
        for (int i = n - 1; i < 2 * n; i++) {
            result = min(result, leftMin[i] - rightMax[i + 1]);
        }
        
        return result;
    }
};