/*
-------------------------------------------------------
Problem 1569. Number of Ways to Reorder Array to Get Same BST

Approach : Combinatorics + Divide and Conquer
Pattern  : BST, Recursion, Pascal's Triangle

Time      : O(n^2)
Aux Space : O(n^2)

Key Insight:
Partition elements by value relative to the root.
Interleave the left and right subtree sequences in
C(n - 1, leftSize) ways.

Subtract 1 to exclude the original ordering.

-------------------------------------------------------
*/

import java.util.ArrayList;
import java.util.List;

class Solution {
    private static final long MOD = 1_000_000_007L;
    private long[][] choose;

    private long dfs(List<Integer> nums) {
        int n = nums.size();

        if (n <= 2) {
            return 1;
        }

        int root = nums.get(0);
        List<Integer> left = new ArrayList<>();
        List<Integer> right = new ArrayList<>();

        for (int i = 1; i < n; i++) {
            int value = nums.get(i);

            if (value < root) {
                left.add(value);
            } else {
                right.add(value);
            }
        }

        long ways = choose[n - 1][left.size()];

        ways = ways * dfs(left) % MOD;
        ways = ways * dfs(right) % MOD;

        return ways;
    }

    public int numOfWays(int[] nums) {
        int n = nums.length;

        choose = new long[n + 1][n + 1];

        for (int i = 0; i <= n; i++) {
            choose[i][0] = choose[i][i] = 1;

            for (int j = 1; j < i; j++) {
                choose[i][j] =
                    (choose[i - 1][j - 1] + choose[i - 1][j]) % MOD;
            }
        }

        List<Integer> values = new ArrayList<>();

        for (int value : nums) {
            values.add(value);
        }

        return (int) ((dfs(values) - 1 + MOD) % MOD);
    }
}