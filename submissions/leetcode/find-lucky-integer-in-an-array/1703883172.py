class Solution:
    def findLucky(self, arr: List[int]) -> int:
        count = {}
        for num in arr:
            count[num] = count.get(num, 0) + 1
        
        lucky = -1
        for num, freq in count.items():
            if num == freq:
                lucky = max(lucky, num)
        
        return lucky