from collections import Counter

class Solution:
    def minGroupsForValidAssignment(self, nums: List[int]) -> int:
        freq = Counter(nums)
        min_groups = float('inf')

        for k in range(1, min(freq.values()) + 1):
            total_groups = 0
            valid = True
            for count in freq.values():
                if count // k < count % k:
                    valid = False
                    break
                total_groups += (count + k) // (k + 1)
            if valid:
                min_groups = min(min_groups, total_groups)

        return min_groups
