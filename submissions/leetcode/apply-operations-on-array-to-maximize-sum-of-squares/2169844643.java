/*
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
*/

class Solution {
    public int maxSum(List<Integer> nums, int k) {
        final long MOD = 1_000_000_007L;
        int[] cnt = new int[31];

        for (int num : nums) {
            for (int i = 0; i < 31; i++) {
                if (((num >> i) & 1) == 1)
                    cnt[i]++;
            }
        }

        long ans = 0;

        for (int j = 0; j < k; j++) {
            long x = 0;

            for (int i = 0; i < 31; i++) {
                if (cnt[i] > 0) {
                    x |= (1L << i);
                    cnt[i]--;
                }
            }

            ans = (ans + x * x) % MOD;
        }

        return (int) ans;
    }
}