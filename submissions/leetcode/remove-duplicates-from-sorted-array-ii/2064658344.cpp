/*
## Complexity Analysis

**Time Complexity:** `O(n)`
- Single traversal of the array.
- Each element is processed exactly once.

**Space Complexity:** `O(1)`
- In-place modification using only one pointer (`k`).
*/


class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int k = 0;

        for (int num : nums) {
            if (k < 2 || num != nums[k - 2]) {
                nums[k++] = num;
            }
        }

        return k;
    }
};