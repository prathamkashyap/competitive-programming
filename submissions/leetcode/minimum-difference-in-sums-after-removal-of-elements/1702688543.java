class Solution {
    public long minimumDifference(int[] nums) {
        int n = nums.length / 3;
        
        long[] leftMin = new long[3 * n];
        long[] rightMax = new long[3 * n];
        
        PriorityQueue<Integer> minHeap = new PriorityQueue<>((a, b) -> b - a);
        long currSum = 0;
        
        for (int i = 0; i < 3 * n; i++) {
            minHeap.offer(nums[i]);
            currSum += nums[i];
            
            if (minHeap.size() > n) {
                currSum -= minHeap.poll();
            }
            
            if (minHeap.size() == n) {
                leftMin[i] = currSum;
            }
        }
        
        PriorityQueue<Integer> maxHeap = new PriorityQueue<>();
        currSum = 0;
        
        for (int i = 3 * n - 1; i >= 0; i--) {
            maxHeap.offer(nums[i]);
            currSum += nums[i];
            
            if (maxHeap.size() > n) {
                currSum -= maxHeap.poll();
            }
            
            if (maxHeap.size() == n) {
                rightMax[i] = currSum;
            }
        }
        
        long result = Long.MAX_VALUE;
        
        for (int i = n - 1; i < 2 * n; i++) {
            result = Math.min(result, leftMin[i] - rightMax[i + 1]);
        }
        
        return result;
    }
}