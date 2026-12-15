/*
## Complexity Analysis

**Time Complexity:** `O(n)`
- Single traversal of the array.
- Each element is processed exactly once.

**Space Complexity:** `O(1)`
- Only two integer variables (`i` and `k`) are used.
- No extra data structures are allocated.
*/

class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int k=0;
        for (int i=0; i<nums.size(); i++){
            if (nums[i] != val) {
                nums[k] = nums[i];
                k++;
            }
        }
        return k;
    }
};