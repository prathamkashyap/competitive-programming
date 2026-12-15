/*
## Complexity Analysis

**Time Complexity:** `O(n)`
- Single traversal of the array.
- Each price is processed exactly once.

**Space Complexity:** `O(1)`
- Uses only two variables (`minPrice` and `maxProfit`).
*/

class Solution {
    public int maxProfit(int[] prices) {
        int minPrice = Integer.MAX_VALUE;
        int maxProfit = 0;
        for (int price : prices) {
            if (price < minPrice) {
                minPrice = price;
            } else if (price - minPrice > maxProfit) {
                maxProfit = price - minPrice;
            }
        }
        return maxProfit;
    }
}
