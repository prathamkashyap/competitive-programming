class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        // // Failed Solution
        // sort(nums.begin(), nums.end());
        // int pos = 1;
        // for (int i=0; i<nums.size(); i++) {
        //     if (nums[i] <= 0) continue;
        //     if (nums[i] == nums[i+1]) continue;
        //     if (nums[i] != pos) return pos;
        //     pos++;
        // }
        // return pos;

        // Editorial Solution
        int n = nums.size();
        vector<bool> seen(n+1, false);

        for (int num : nums) {
            if (num > 0 && num <= n) {
                seen[num] = true;
            }
        }

        for (int i=1; i<=n; i++) {
            if (!seen[i]) {
                return i;
            }
        }

        return n+1;
    }
};