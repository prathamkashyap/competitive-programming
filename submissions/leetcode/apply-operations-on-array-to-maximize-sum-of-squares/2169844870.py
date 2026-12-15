"""
-------------------------------------------------------
Problem 2897. Apply Operations on Array to Maximize Sum of Squares

Approach : Greedy + Bit Manipulation
Pattern  : Array, Greedy, Bit Manipulation

Time      : O(31 * (n + k))
Aux Space : O(1)
Output    : O(1)

Key Insight:
Count the number of set bits at each bit position.

For each of the k numbers:
- Include every bit whose count is positive.
- Decrease the count of each included bit.
- Add the square of the constructed number to the answer.

Concentrating available bits into larger numbers
maximizes the sum of squares.

-------------------------------------------------------
"""

class Solution:
    def maxSum(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        cnt = [0] * 31

        for num in nums:
            for i in range(31):
                if (num >> i) & 1:
                    cnt[i] += 1

        ans = 0

        for _ in range(k):
            x = 0

            for i in range(31):
                if cnt[i] > 0:
                    x |= 1 << i
                    cnt[i] -= 1

            ans = (ans + x * x) % MOD

        return ans