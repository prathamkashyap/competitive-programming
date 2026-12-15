/*
## Complexity Analysis

**Time Complexity:** `O(n log n)`
- `n` insertions into `set`, each taking `O(log n)`.
- Copying elements back to the array takes `O(n)`.

**Space Complexity:** `O(n)`
- The `set` stores up to `n` unique elements.


class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        set<int> st;
        for (int i=0; i<nums.size(); i++){
            st.insert(nums[i]);
        }
        int cnt = 0;
        for (int s : st){
            nums[cnt] = s;
            cnt++;
        }
        return st.size();
    }
};
*/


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
        if (nums.empty()) return 0;

        int k = 1;

        for (int i = 1; i < nums.size(); i++) {
            if (nums[i] != nums[k - 1]) {
                nums[k] = nums[i];
                k++;
            }
        }

        return k;
    }
};