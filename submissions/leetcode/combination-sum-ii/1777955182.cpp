class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end()); // sort for duplicates handling
        vector<vector<int>> ans;
        vector<int> curr;
        backtrack(candidates, target, 0, curr, ans);
        return ans;
    }

private:
    void backtrack(vector<int>& nums, int target, int start,
                   vector<int>& curr, vector<vector<int>>& ans) {
        if (target == 0) {
            ans.push_back(curr);
            return;
        }
        for (int i = start; i < nums.size(); i++) {
            if (i > start && nums[i] == nums[i - 1]) continue; // skip duplicates
            if (nums[i] > target) break; // pruning
            curr.push_back(nums[i]);
            backtrack(nums, target - nums[i], i + 1, curr, ans);
            curr.pop_back();
        }
    }
};
