/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- The `right` pointer traverses the array once.
- The `left` pointer also traverses the array at most once.
- Each element is added to and removed from the window at most one time.

**Space Complexity:** `O(1)`
- Only a few variables are used to maintain the sliding window.

*/

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {

        int n = nums.size();
        int left = 0;
        int sum = 0;
        int ans = INT_MAX;

        for (int right = 0; right < n; right++) {
            sum += nums[right];

            while (sum >= target) {
                ans = min(ans, right - left + 1);
                sum -= nums[left];
                left++;
            }
        }

        return (ans == INT_MAX) ? 0 : ans;
    }
};