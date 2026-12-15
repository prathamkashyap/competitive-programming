class Solution {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int max_or = 0, ans = 0;
        for (int x : nums) max_or |= x;
        function<void(int, int)> dfs = [&](int i, int curr) {
            if (i == nums.size()) {
                if (curr == max_or) ans++;
                return;
            }
            dfs(i + 1, curr);
            dfs(i + 1, curr | nums[i]);
        };
        dfs(0, 0);
        return ans;
    }
};
