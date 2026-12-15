class Solution:
    def maximumLength(self, nums: List[int], k: int) -> int:
        max_len = 0
        
        for target in range(k):
            dp = {}
            for num in nums:
                mod = num % k
                prev_mod = (target - mod) % k
                
                if prev_mod in dp:
                    dp[mod] = max(dp.get(mod, 0), dp[prev_mod] + 1)
                else:
                    dp[mod] = max(dp.get(mod, 0), 1)
            
            max_len = max(max_len, max(dp.values()) if dp else 0)
        
        return max_len