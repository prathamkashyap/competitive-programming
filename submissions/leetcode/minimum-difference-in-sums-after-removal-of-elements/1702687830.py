class Solution:
    def minimumDifference(self, nums: List[int]) -> int:
        n = len(nums) // 3
        
        left_min = [0] * (3 * n)
        right_max = [0] * (3 * n)
        
        min_heap = []
        curr_sum = 0
        
        for i in range(3 * n):
            heapq.heappush(min_heap, -nums[i])
            curr_sum += nums[i]
            
            if len(min_heap) > n:
                curr_sum += heapq.heappop(min_heap)
            
            if len(min_heap) == n:
                left_min[i] = curr_sum
        
        max_heap = []
        curr_sum = 0
        
        for i in range(3 * n - 1, -1, -1):
            heapq.heappush(max_heap, nums[i])
            curr_sum += nums[i]
            
            if len(max_heap) > n:
                curr_sum -= heapq.heappop(max_heap)
            
            if len(max_heap) == n:
                right_max[i] = curr_sum
        
        result = float('inf')
        
        for i in range(n - 1, 2 * n):
            result = min(result, left_min[i] - right_max[i + 1])
        
        return result