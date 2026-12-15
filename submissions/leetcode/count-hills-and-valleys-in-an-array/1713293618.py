class Solution:
    def countHillValley(self, nums: list[int]) -> int:
        count = 0
        prev = 0
        n = len(nums)
        
        for i in range(1, n - 1):
            if nums[i] == nums[i + 1]:
                continue
            
            if (nums[i] > nums[prev] and nums[i] > nums[i + 1]) or \
               (nums[i] < nums[prev] and nums[i] < nums[i + 1]):
                count += 1
                
            prev = i
        
        return count
