/*
-------------------------------------------------------
Problem. Count Integers Appearing in a Single Block

Approach : Last Occurrence Tracking

Time      : O(n)
Aux Space : O(1)

-------------------------------------------------------
*/

class Solution {
public:
    int countSpecialIntegers(vector<int>& nums) {
        vector<int> last(101, -1);
        vector<bool> special(101, true);

        for (int i = 0; i < nums.size(); i++) {
            int x = nums[i];

            if (last[x] != -1 && last[x] != i - 1)
                special[x] = false;

            last[x] = i;
        }

        int ans = 0;

        for (int x = 1; x <= 100; x++) {
            if (last[x] != -1 && special[x])
                ans++;
        }

        return ans;
    }
};