// -------------------------------------------------------
// Problem 120. Triangle

// Approach : Dynamic Programming (Bottom-Up)
// Pattern  : DP

// Time      : O(n²)
// Aux Space : O(n)
// Output    : O(1)

// Key Insight:
// Initialize the DP array with the last row of the triangle.
// Then process the triangle from bottom to top. Each cell is
// updated using the minimum of its two adjacent children in
// the row below, so the top element eventually stores the
// minimum path sum.

// -------------------------------------------------------

class Solution {
    public int minimumTotal(List<List<Integer>> triangle) {
        int n = triangle.size();
        int[] dp = new int[n];

        for (int i=0; i<n; i++) {
            dp[i] = triangle.get(n-1).get(i);
        }

        for (int row = n - 2; row >= 0; row--) {
            for (int col = 0; col <= row; col++) {
                dp[col] = triangle.get(row).get(col) 
                + Math.min(dp[col], dp[col+1]);
            }
        }

        return dp[0];
    }
}