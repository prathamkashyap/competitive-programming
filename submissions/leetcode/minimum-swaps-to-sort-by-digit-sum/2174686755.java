/*
-------------------------------------------------------
Problem 3551. Minimum Swaps to Sort by Digit Sum

Approach : Sorting + Cycle Detection
Pattern  : Arrays, Hashing, Permutations

Time      : O(n log n) expected
Aux Space : O(n)

Key Insight:
Sort elements by (digit sum, value).

Map each value to its target sorted index.
Each permutation cycle of length k requires k - 1 swaps.

-------------------------------------------------------
*/

import java.util.Arrays;
import java.util.HashMap;
import java.util.Map;

class Solution {
    private int digitSum(int x) {
        int sum = 0;

        while (x > 0) {
            sum += x % 10;
            x /= 10;
        }

        return sum;
    }

    public int minSwaps(int[] nums) {
        int n = nums.length;
        int[][] order = new int[n][2];

        for (int i = 0; i < n; i++) {
            order[i][0] = digitSum(nums[i]);
            order[i][1] = nums[i];
        }

        Arrays.sort(order, (a, b) -> {
            if (a[0] != b[0]) {
                return Integer.compare(a[0], b[0]);
            }

            return Integer.compare(a[1], b[1]);
        });

        Map<Integer, Integer> targetIndex = new HashMap<>();

        for (int i = 0; i < n; i++) {
            targetIndex.put(order[i][1], i);
        }

        boolean[] visited = new boolean[n];
        int swaps = 0;

        for (int i = 0; i < n; i++) {
            if (visited[i]) {
                continue;
            }

            int j = i;
            int cycleSize = 0;

            while (!visited[j]) {
                visited[j] = true;
                j = targetIndex.get(nums[j]);
                cycleSize++;
            }

            swaps += cycleSize - 1;
        }

        return swaps;
    }
}