/*

## Complexity Analysis

**Time Complexity:** `O(n)` (Average Case)
- Each element is inserted into the `unordered_set` at most once.
- Each element is removed at most once.
- `find()`, `insert()`, and `erase()` take average `O(1)` time.
- Therefore, the overall time complexity is `O(n)`.

**Space Complexity:** `O(min(n, k))`
- The sliding window stores at most `k` elements.
- If `k > n`, it stores at most `n` elements.

*/

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_set<int> window;

        for (int i = 0; i < nums.size(); i++) {

            if (window.count(nums[i]))
                return true;

            window.insert(nums[i]);

            if (window.size() > k)
                window.erase(nums[i - k]);
        }

        return false;
    }
};