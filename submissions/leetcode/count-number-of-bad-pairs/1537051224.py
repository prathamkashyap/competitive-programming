class Solution:
    def countBadPairs(self, nums: List[int]) -> int:
        n = len(nums)
        total_pairs = (n * (n - 1)) // 2
        freq = defaultdict(int)
        good_pairs = 0

        for i, num in enumerate(nums):
            val = num - i
            good_pairs += freq[val]
            freq[val] += 1

        return total_pairs - good_pairs
