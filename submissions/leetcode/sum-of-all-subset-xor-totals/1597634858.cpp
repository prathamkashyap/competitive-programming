class Solution {
public:
    int subsetXORSum(vector<int>& nums) {
        return dfs(nums, 0, 0);
    }

private:
    int dfs(vector<int>& nums, int index, int currXOR) {
        if (index == nums.size()) return currXOR;
        int include = dfs(nums, index + 1, currXOR ^ nums[index]);
        int exclude = dfs(nums, index + 1, currXOR);
        return include + exclude;
    }
};
