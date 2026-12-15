/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- Single traversal of the array.
- The farthest reachable index is updated in constant time.

**Space Complexity:** `O(1)`
- Uses only one extra variable (`farthest`).

*/

class Solution {
public:
    bool canJump(vector<int>& nums) {

        int farthest = 0;

        for (int i = 0; i < nums.size(); i++) {

            if (i > farthest)
                return false;

            farthest = max(farthest, i + nums[i]);

            if (farthest >= nums.size() - 1)
                return true;
        }

        return true;
    }
};